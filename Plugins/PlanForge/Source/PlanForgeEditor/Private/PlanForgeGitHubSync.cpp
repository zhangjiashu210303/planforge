#include "PlanForgeGitHubSync.h"
#include "PlanForgeFloorPlan.h"
#include "PlanForgeBuildingModule.h"
#include "HttpModule.h"
#include "Interfaces/IHttpRequest.h"
#include "Interfaces/IHttpResponse.h"
#include "Json.h"
#include "JsonUtilities.h"
#include "Misc/Base64.h"
#include "Misc/FileHelper.h"
#include "Misc/PackageName.h"
#include "Misc/Paths.h"
#include "HAL/PlatformProcess.h"
#include "HAL/PlatformFileManager.h"

#define LOCTEXT_NAMESPACE "PlanForgeGitHubSync"

FString FPlanForgeGitHubSync::GetConfigString(const FString& Key, const FString& Default)
{
    // 环境变量优先，便于 CI / 本地调试
    const FString EnvName = Key == TEXT("Token") ? TEXT("PLANFORGE_GITHUB_TOKEN") : FString();
    if (!EnvName.IsEmpty())
    {
        const FString Env = FPlatformMisc::GetEnvironmentVariable(*EnvName);
        if (!Env.IsEmpty()) return Env;
    }
    if (Key == TEXT("Token"))
    {
        const FString Env2 = FPlatformMisc::GetEnvironmentVariable(TEXT("GITHUB_TOKEN"));
        if (!Env2.IsEmpty()) return Env2;
    }

    const TCHAR* Section = TEXT("/Script/PlanForgeEditor.PlanForgeGitHubSettings");
    FString Value;
    if (GConfig && GConfig->GetString(Section, *Key, Value, GGameIni) && !Value.IsEmpty())
    {
        return Value;
    }

    // 插件自带的配置文件不一定被 GGameIni 加载，这里显式读取。
    const FString PluginIni = FPaths::Combine(FPaths::ProjectPluginsDir(), TEXT("PlanForge/Config/DefaultPlanForge.ini"));
    if (FPaths::FileExists(PluginIni))
    {
        GConfig->LoadFile(PluginIni);
        if (GConfig->GetString(Section, *Key, Value, PluginIni) && !Value.IsEmpty())
        {
            return Value;
        }
    }
    return Default;
}

FString FPlanForgeGitHubSync::ExportToJson(UPlanForgeFloorPlan* Asset)
{
    TSharedPtr<FJsonObject> Root = MakeShared<FJsonObject>();
    Root->SetStringField(TEXT("app"), TEXT("PlanForgeUE"));
    Root->SetStringField(TEXT("title"), Asset->Title);
    Root->SetNumberField(TEXT("height"), Asset->Height);
    Root->SetBoolField(TEXT("multiLayer"), Asset->bMultiLayer);
    Root->SetNumberField(TEXT("grid"), Asset->GridSize);

    TArray<TSharedPtr<FJsonValue>> Layers;
    for (const FPlanForgeLayer& L : Asset->Layers)
    {
        TSharedPtr<FJsonObject> O = MakeShared<FJsonObject>();
        O->SetStringField(TEXT("id"), L.Id.ToString());
        O->SetStringField(TEXT("key"), L.Key);
        O->SetStringField(TEXT("name"), L.Name);
        O->SetNumberField(TEXT("anchorX"), L.Anchor.X);
        O->SetNumberField(TEXT("anchorY"), L.Anchor.Y);
        O->SetNumberField(TEXT("zOffset"), L.ZOffset);
        O->SetBoolField(TEXT("visible"), L.bVisible);
        Layers.Add(MakeShared<FJsonValueObject>(O));
    }
    Root->SetArrayField(TEXT("layers"), Layers);

    TArray<TSharedPtr<FJsonValue>> Objects;
    for (const FPlanForgeObject& Obj : Asset->Objects)
    {
        TSharedPtr<FJsonObject> O = MakeShared<FJsonObject>();
        O->SetStringField(TEXT("id"), Obj.Id.ToString());
        O->SetNumberField(TEXT("type"), (int32)Obj.Type);
        O->SetStringField(TEXT("layer"), Obj.Layer);
        O->SetNumberField(TEXT("x"), Obj.X);
        O->SetNumberField(TEXT("y"), Obj.Y);
        O->SetNumberField(TEXT("x1"), Obj.X1);
        O->SetNumberField(TEXT("y1"), Obj.Y1);
        O->SetNumberField(TEXT("x2"), Obj.X2);
        O->SetNumberField(TEXT("y2"), Obj.Y2);
        O->SetNumberField(TEXT("w"), Obj.W);
        O->SetNumberField(TEXT("h"), Obj.H);
        O->SetNumberField(TEXT("angle"), Obj.Angle);
        O->SetNumberField(TEXT("thickness"), Obj.Thickness);
        O->SetNumberField(TEXT("width"), Obj.Width);
        O->SetStringField(TEXT("name"), Obj.Name);
        O->SetStringField(TEXT("text"), Obj.Text);
        Objects.Add(MakeShared<FJsonValueObject>(O));
    }
    Root->SetArrayField(TEXT("objects"), Objects);

    FString Out;
    const TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&Out);
    FJsonSerializer::Serialize(Root.ToSharedRef(), Writer);
    return Out;
}

bool FPlanForgeGitHubSync::Request(const FString& Verb, const FString& Url, const FString& Body, int32& OutStatus, FString& OutResponse)
{
    TSharedPtr<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
    Request->SetVerb(Verb);
    Request->SetURL(Url);
    Request->SetHeader(TEXT("Accept"), TEXT("application/vnd.github+json"));
    Request->SetHeader(TEXT("User-Agent"), TEXT("PlanForgeUE"));
    const FString Token = GetConfigString(TEXT("Token"), TEXT(""));
    if (!Token.IsEmpty())
    {
        Request->SetHeader(TEXT("Authorization"), FString::Printf(TEXT("Bearer %s"), *Token));
    }
    if (!Body.IsEmpty())
    {
        Request->SetHeader(TEXT("Content-Type"), TEXT("application/json"));
        Request->SetContent(TCHAR_TO_UTF8(*Body));
    }

    struct FRequestState
    {
        int32 Status = 0;
        FString Response;
        bool bDone = false;
    };
    TSharedPtr<FRequestState> State = MakeShared<FRequestState>();
    Request->OnRequestComplete.BindLambda([State](FHttpRequestPtr, FHttpResponsePtr Response, bool bConnected)
    {
        State->Status = Response.IsValid() ? Response->GetResponseCode() : 0;
        State->Response = Response.IsValid() ? Response->GetContentAsString() : FString();
        State->bDone = true;
    });
    Request->ProcessRequest();

    const double Start = FPlatformTime::Seconds();
    while (!State->bDone && FPlatformTime::Seconds() - Start < 60.0)
    {
        FPlatformProcess::Sleep(0.01f);
    }
    OutStatus = State->Status;
    OutResponse = State->Response;
    return State->bDone;
}

bool FPlanForgeGitHubSync::PutFile(const FString& RepoPath, const FString& Base64Content, const FString& Message, FString& OutError)
{
    const FString Owner = GetConfigString(TEXT("Owner"), TEXT("zhangjiashu210303"));
    const FString Repo = GetConfigString(TEXT("Repo"), TEXT("planforge"));
    const FString Branch = GetConfigString(TEXT("Branch"), TEXT("main"));
    FString EncodedPath = RepoPath;
    EncodedPath.ReplaceInline(TEXT(" "), TEXT("%20"));
    const FString BaseUrl = FString::Printf(TEXT("https://api.github.com/repos/%s/%s/contents/%s"), *Owner, *Repo, *EncodedPath);

    FString Sha;
    int32 Status = 0;
    FString Response;
    if (Request(TEXT("GET"), BaseUrl + FString::Printf(TEXT("?ref=%s"), *Branch), TEXT(""), Status, Response) && Status == 200)
    {
        TSharedPtr<FJsonObject> Json;
        const TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(Response);
        if (FJsonSerializer::Deserialize(Reader, Json) && Json.IsValid())
        {
            Sha = Json->GetStringField(TEXT("sha"));
        }
    }

    TSharedPtr<FJsonObject> Payload = MakeShared<FJsonObject>();
    Payload->SetStringField(TEXT("message"), Message);
    Payload->SetStringField(TEXT("content"), Base64Content);
    Payload->SetStringField(TEXT("branch"), Branch);
    if (!Sha.IsEmpty()) Payload->SetStringField(TEXT("sha"), Sha);

    FString Body;
    const TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&Body);
    FJsonSerializer::Serialize(Payload.ToSharedRef(), Writer);

    Status = 0; Response.Empty();
    if (!Request(TEXT("PUT"), BaseUrl, Body, Status, Response))
    {
        OutError = TEXT("请求超时");
        return false;
    }
    if (Status < 200 || Status >= 300)
    {
        OutError = FString::Printf(TEXT("HTTP %d: %s"), Status, *Response.Left(300));
        return false;
    }
    return true;
}

bool FPlanForgeGitHubSync::SyncFloorPlan(UPlanForgeFloorPlan* Asset, FString* OutMessage)
{
    if (!Asset)
    {
        if (OutMessage) *OutMessage = TEXT("资产为空");
        return false;
    }

    FString AssetName = Asset->GetName();
    AssetName.ReplaceInline(TEXT("/"), TEXT("_"));
    const FString Json = ExportToJson(Asset);
    const FString JsonPath = FString::Printf(TEXT("Content/PlanForge/%s.json"), *AssetName);
    const FString UAssetPath = FString::Printf(TEXT("Content/PlanForge/%s.uasset"), *AssetName);

    FTCHARToUTF8 Utf8Json(*Json);
    const FString JsonBase64 = FBase64::Encode(reinterpret_cast<const uint8*>(Utf8Json.Get()), Utf8Json.Length());

    FString Error;
    if (!PutFile(JsonPath, JsonBase64, FString::Printf(TEXT("Sync PlanForge JSON: %s"), *AssetName), Error))
    {
        if (OutMessage) *OutMessage = TEXT("JSON 上传失败：") + Error;
        return false;
    }

    const FString PackageName = Asset->GetOutermost()->GetName();
    const FString Filename = FPackageName::LongPackageNameToFilename(PackageName, FPackageName::GetAssetPackageExtension());
    if (!Filename.IsEmpty())
    {
        TArray<uint8> Bytes;
        if (FFileHelper::LoadFileToArray(Bytes, *Filename) && Bytes.Num() > 0)
        {
            PutFile(UAssetPath, FBase64::Encode(Bytes), FString::Printf(TEXT("Sync PlanForge asset: %s"), *AssetName), Error);
        }
    }

    if (OutMessage) *OutMessage = TEXT("已同步到 GitHub");
    return true;
}

#undef LOCTEXT_NAMESPACE
