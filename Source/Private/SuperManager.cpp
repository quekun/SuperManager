// Copyright Epic Games, Inc. All Rights Reserved.

#include "SuperManager.h"

#include "AssetToolsModule.h"
#include "ContentBrowserModule.h"
#include "DebugHeader.h"
#include "EditorAssetLibrary.h"
#include "LevelEditor.h"
#include "SceneOutlinerModule.h"
#include "Selection.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "CustomOutlinerColumn/OutlinerSelectionLockColumn.h"
#include "CustomStyle/SuperManagerStyle.h"
#include "CustomUICommands/SuperManagerUICommands.h"
#include "SlateWidgets/AdvancedDeletionWidget.h"
#include "Subsystems/EditorActorSubsystem.h"
#include "Widgets/Testing/SStarshipSuite.h"


#define LOCTEXT_NAMESPACE "FSuperManagerModule"

void FSuperManagerModule::StartupModule()
{
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module
	FSuperManagerStyle::InitializeIcons();
	InitCBMenuExtension();
	
	FSuperManagerUICommands::Register();
	InitCustomHotKeys();
	InitLevelMenuExtension();
	
	InitSelectionLock();
	RegisterCustomDeletionTab();
	
	InitSceneOutlinerColumnExtension();
}

void FSuperManagerModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.
	UnregisterCustomDeletionTab();
	FSuperManagerStyle::ShutDown();
	FSuperManagerUICommands::Unregister();
}



static FAutoConsoleCommand GStarshipGalleryCommand(
	TEXT("StarshipGallery"),
	TEXT("Open the Slate STARSHIP GALLERY widget and style gallery"),
	FConsoleCommandDelegate::CreateStatic(&RestoreStarshipSuite)
);

#pragma region SceneOutlinerColumnExtension
	
void FSuperManagerModule::InitSceneOutlinerColumnExtension()
{
	FSceneOutlinerColumnInfo ColumnInfo{
		ESceneOutlinerColumnVisibility::Visible,
		1,
		FCreateSceneOutlinerColumn::CreateRaw(this,
			&FSuperManagerModule::OnCreateSceneOutlinerColumn)
	};
	
	FModuleManager::Get().LoadModuleChecked<FSceneOutlinerModule>("SceneOutliner")
	.RegisterDefaultColumnType<FOutlinerSelectionLockColumn>(ColumnInfo);
}

void FSuperManagerModule::ProcessRowWidgetStateChange(ECheckBoxState NewState, AActor* ActorToChangeCheckState)
{
	if (!IsValid(ActorToChangeCheckState)) {return;}
	if (!GetEditorActorSubsystem()) {return;}
	
	switch (NewState) {
	case ECheckBoxState::Unchecked:
		//unlock
		ActorToChangeCheckState->Tags.Remove("Locked");
		EditorActorSubsystem->SetActorSelectionState(ActorToChangeCheckState,true);
		DebugHeader::ShowNotifyInfo(ActorToChangeCheckState->GetActorLabel()+
			" Unlocked");
		break;
	case ECheckBoxState::Checked:
		//lock
		ActorsLocked.Add(ActorToChangeCheckState);
		ActorToChangeCheckState->Tags.Add("Locked");
		EditorActorSubsystem->SetActorSelectionState(ActorToChangeCheckState,false);
		DebugHeader::ShowNotifyInfo(ActorToChangeCheckState->GetActorLabel()+
			" Locked");
		break;
	case ECheckBoxState::Undetermined:
		break;
	}
}

TSharedRef<ISceneOutlinerColumn> FSuperManagerModule::OnCreateSceneOutlinerColumn(ISceneOutliner& SceneOutliner)
{
	return MakeShared<FOutlinerSelectionLockColumn>(SceneOutliner);
}

#pragma endregion


#pragma region ComboBox
void FSuperManagerModule::FilterUnusedAssets(const TArray<TSharedPtr<FAssetData>>& StoredAssetDatas,
	TArray<TSharedPtr<FAssetData>>& AssetDatasToList)
{
	AssetDatasToList.Empty();
	for (const TSharedPtr<FAssetData>& StoredAssetData : StoredAssetDatas)
	{
		if (UEditorAssetLibrary::FindPackageReferencersForAsset(
			StoredAssetData->GetObjectPathString()).Num()>0) {continue;}
		
		if (!StoredAssetData.IsValid() ||
			StoredAssetData->AssetClassPath == UWorld::StaticClass()->GetClassPathName())
		{
			continue;
		}
		
		if (StoredAssetData->AssetClassPath.GetPackageName() == FName(TEXT("/Script/Blutility")))
		{
			continue;
		}
			
		AssetDatasToList.Add(StoredAssetData);
	}
}

void FSuperManagerModule::ShowSameNameAssets(const TArray<TSharedPtr<FAssetData>>& StoredAssetDatas,
	TArray<TSharedPtr<FAssetData>>& AssetDatasToList)
{
	AssetDatasToList.Empty();
	TArray<FString> OutPaths;
	for (const TSharedPtr<FAssetData>& AssetData : StoredAssetDatas)
	{
		OutPaths.Empty();
		AssetPackagePaths.MultiFind(AssetData->AssetName,OutPaths);
		if (OutPaths.Num()>1)
		{
			AssetDatasToList.Add(AssetData);
		}
	}
}

#pragma endregion

#pragma region CBMenuExtension

void FSuperManagerModule::InitCBMenuExtension()
{
	TArray<FContentBrowserMenuExtender_SelectedPaths>& CBMenuExtender{
		FModuleManager::Get().LoadModuleChecked<FContentBrowserModule>(TEXT("ContentBrowser")).
		GetAllPathViewContextMenuExtenders()
	};
	
	// FContentBrowserMenuExtender_SelectedPaths CustomCBMenuDelegate;
	// CustomCBMenuDelegate.BindRaw(this,&FSuperManagerModule::CBMenuExtend);
	// CBMenuExtender.Add(CustomCBMenuDelegate);
	
	CBMenuExtender.Add(FContentBrowserMenuExtender_SelectedPaths::
		CreateRaw(this,&FSuperManagerModule::CBMenuExtend));
	
}

TSharedRef<FExtender> FSuperManagerModule::CBMenuExtend(const TArray<FString>& SelectedPaths)
{
	TSharedRef<FExtender> Extender(new FExtender());
	
	FolderPathsSelected=SelectedPaths;
	Extender->AddMenuExtension(
		FName("Delete"),
		EExtensionHook::After,
		TSharedPtr<FUICommandList>(),
		FMenuExtensionDelegate::CreateRaw(this,&FSuperManagerModule::AddCBMenuEntry)
	);

	return Extender;
}

void FSuperManagerModule::AddCBMenuEntry(FMenuBuilder& MenuBuilder)
{
	MenuBuilder.AddMenuEntry(
		FText::FromString("Delete Unused Assets"),
		FText::FromString("Safely delete unused assets"),
		FSlateIcon(FSuperManagerStyle::GetStyleSetName(),
			FName("ContentBrower.DeleteUnusedAsset")),
		FExecuteAction::CreateRaw(this,&FSuperManagerModule::
			OnDeleteUnusedAssetsBottonClicked)
	);
	MenuBuilder.AddMenuEntry(
		FText::FromString("Delete empty files"),
		FText::FromString("Safely delete all empty files"),
		FSlateIcon(FSuperManagerStyle::GetStyleSetName(),
			FName("ContentBrower.DeleteEmptyFolders")),
		FExecuteAction::CreateRaw(this,&FSuperManagerModule::
			OnDeleteEmptyFilesBottonClicked)
	);
	MenuBuilder.AddMenuEntry(
		FText::FromString("Advanced Deletion"),
		FText::FromString("List assets by specific condition for deletion"),
		FSlateIcon(FSuperManagerStyle::GetStyleSetName(),
			FName("ContentBrower.AdvanceDeletion")),
		FExecuteAction::CreateRaw(this,&FSuperManagerModule::
			OnAdvancedDeletionBottonClicked)
	);
}

void FSuperManagerModule::PreHandleSelectedFolderPaths(TArray<FString>& SelectedPaths)
{
	if (SelectedPaths.IsEmpty())
	{
		return;
	}

	// 1. 统一规范化路径并按长度升序排序，保证父目录排在前面
	for (FString& Path : SelectedPaths)
	{
		Path.RemoveFromEnd(TEXT("/"));
	}

	SelectedPaths.Sort([](const FString& A, const FString& B)
	{
		return A.Len() < B.Len();
	});
	

	// 2. 过滤受限目录，并剔除父文件夹已被包含的子文件夹路径
	TArray<FString> FilteredPaths;
	FilteredPaths.Reserve(SelectedPaths.Num());

	for (const FString& CandidatePath : SelectedPaths)
	{

		bool bIsSubFolder = false;
		for (const FString& AcceptedParent : FilteredPaths)
		{
			if (CandidatePath.Equals(AcceptedParent, ESearchCase::IgnoreCase) ||
				CandidatePath.StartsWith(AcceptedParent + TEXT("/"), ESearchCase::IgnoreCase))
			{
				bIsSubFolder = true;
				break;
			}
		}

		if (!bIsSubFolder)
		{
			FilteredPaths.Add(CandidatePath);
		}
	}

	SelectedPaths = MoveTemp(FilteredPaths);
}



void FSuperManagerModule::UpdateRedirectors()
{
	TArray<UObjectRedirector*> RedirectorsToUpdate;
	
	FARFilter ARFilter;
	ARFilter.bRecursivePaths=true;
	ARFilter.ClassPaths.Add(UObjectRedirector::StaticClass()->GetClassPathName());
	ARFilter.PackagePaths.Emplace("/Game");
	
	TArray<FAssetData> OutRedirectors;
	FModuleManager::Get().LoadModuleChecked<FAssetRegistryModule>("AssetRegistry").
	Get().GetAssets(ARFilter,OutRedirectors);
	
	for (FAssetData& SelectedAssetData : OutRedirectors)
	{
		if (UObjectRedirector* ObjectRedirector{Cast<UObjectRedirector>(SelectedAssetData.GetAsset())})
		{
			RedirectorsToUpdate.Add(ObjectRedirector);
		}
	}
	
	FModuleManager::Get().LoadModuleChecked<FAssetToolsModule>("AssetTools").
	Get().FixupReferencers(RedirectorsToUpdate);
}

void FSuperManagerModule::OnDeleteUnusedAssetsBottonClicked()
{
	if (DockTab.IsValid())
	{
		DebugHeader::ShowMsgDialog(EAppMsgType::Ok,
			"Please close advanced deletion tab before this operation");
		return;
	}
	
	PreHandleSelectedFolderPaths(FolderPathsSelected);
	
	UpdateRedirectors();
	
	//List All Wait-to-checked Assets
	TArray<FString> SelectedAssets;
	for (const FString& FolderPathSelected: FolderPathsSelected)
	{
		if (!FolderPathSelected.Contains("/Game/Developers")&&
			!FolderPathSelected.Contains("/Game/Collections")&&
			!FolderPathSelected.Contains("/Game/__ExternalActors__")&&
			!FolderPathSelected.Contains("/Game/__ExternalObjects__"))

		{
			for (const FString& FolderPath : FolderPathsSelected)
			{
				SelectedAssets.Append(UEditorAssetLibrary::ListAssets(FolderPath));
			}
		}
	}
	if (SelectedAssets.Num()==0)
	{
		DebugHeader::ShowMsgDialog(EAppMsgType::Ok,"No Assets Selected");
		return;
	}
	
	
	//Get all UnusedAssetDatas;
	int32 UnusedAssetNum{0};
	TArray<FAssetData> ToDeletedAssetDatas;
	for (const FString& AssetPath : SelectedAssets)
	{	
		TArray<FString>CurrentRef{UEditorAssetLibrary::FindPackageReferencersForAsset(AssetPath)};
		if (!CurrentRef.Num()==0) {continue;}
		
		FAssetData CurrentAssetData{UEditorAssetLibrary::FindAssetData(AssetPath)};
		if (!CurrentAssetData.IsValid() ||
			CurrentAssetData.AssetClassPath == UWorld::StaticClass()->GetClassPathName())
		{
			continue;
		}
		
		if (CurrentAssetData.AssetClassPath.GetPackageName() == FName(TEXT("/Script/Blutility")))
		{
			continue;
		}
		
		if (!UEditorAssetLibrary::DoesAssetExist(AssetPath)) {continue;}
		
		UnusedAssetNum++;
		ToDeletedAssetDatas.Add(CurrentAssetData);
	}
	if (UnusedAssetNum==0)
	{
		DebugHeader::ShowMsgDialog(EAppMsgType::Ok,"No assets unused among selected files");
		return;
	}
	
	//Delete or not
	const EAppReturnType::Type MsgResult{
		DebugHeader::ShowMsgDialog(EAppMsgType::YesNo,FString::Printf(
		TEXT("Unused Assets Selected: %d \n Are you sure to delete?"),UnusedAssetNum))
	};
	if (MsgResult==EAppReturnType::No) {return;}
	
	ObjectTools::DeleteAssets(ToDeletedAssetDatas);
}

void FSuperManagerModule::OnDeleteEmptyFilesBottonClicked()
{
	if (DockTab.IsValid())
	{
		DebugHeader::ShowMsgDialog(EAppMsgType::Ok,
			"Please close advanced deletion tab before this operation");
		return;
	}
	
	PreHandleSelectedFolderPaths(FolderPathsSelected);
	UpdateRedirectors();
	
	TArray<FString> EmptyFolderPaths;
	FString EmptyFolderNames;
	int32 DeleteEmptyFilesNum{0};
	for (FString FolderPathSelected: FolderPathsSelected)
	{
		if (!UEditorAssetLibrary::DoesDirectoryHaveAssets(FolderPathSelected))
		{
			EmptyFolderPaths.Add(FolderPathSelected);
			EmptyFolderNames.Append(FolderPathSelected+"\n");
			continue;
		}
		for (FString& Path :
			UEditorAssetLibrary::ListAssets(FolderPathSelected,true,true))
		{
			Path.RemoveFromEnd(TEXT("/"));
			
			if (Path.Contains("/Game/Developers")||
			Path.Contains("/Game/Collections")||
			Path.Contains("/Game/__ExternalActors__")||
			Path.Contains("/Game/__ExternalObjects__"))
			{
				continue;
			}
			
			if (!UEditorAssetLibrary::DoesDirectoryExist(Path)) {continue;}
			if (UEditorAssetLibrary::DoesDirectoryHaveAssets(Path)) {continue;}
			EmptyFolderPaths.Add(Path);
			EmptyFolderNames.Append(Path+"\n");
		}
	}
	if (EmptyFolderPaths.Num()==0)
	{
		DebugHeader::ShowMsgDialog(EAppMsgType::Ok,"No empty files among selected files",false);
		return;
	}
	
	EAppReturnType::Type MsgType{
		DebugHeader::ShowMsgDialog(EAppMsgType::OkCancel,
			FString::FromInt(EmptyFolderPaths.Num())+
			FString(" Empty Folders Found:\n")+
			EmptyFolderNames+
			FString("Would you like to delete these empty files?")
			)
	};
	if (MsgType==EAppReturnType::Cancel) {return;}
	
	for (const FString& EmptyFolderPath:EmptyFolderPaths)
	{
		if (!UEditorAssetLibrary::DeleteDirectory(EmptyFolderPath))
		{
			DebugHeader::Print("Failed to delete "+EmptyFolderPath,FColor::Red);
			continue;
		}
		DeleteEmptyFilesNum++;
	}
	DebugHeader::ShowNotifyInfo("Successfully delete empty file nums: "+
		FString::FromInt(DeleteEmptyFilesNum));
}

void FSuperManagerModule::OnAdvancedDeletionBottonClicked()
{
	FGlobalTabmanager::Get()->TryInvokeTab(FName("AdvanceDeletion"));
}
#pragma endregion


#pragma region LevelMenuExtension
void FSuperManagerModule::InitLevelMenuExtension()
{
	FLevelEditorModule& LevelEditorModule{
		FModuleManager::Get().LoadModuleChecked<FLevelEditorModule>("LevelEditor")
	};
	
	LevelEditorModule.GetGlobalLevelEditorActions()->Append(UICommands.ToSharedRef());
	
	LevelEditorModule.GetAllLevelViewportContextMenuExtenders().Add(
		FLevelEditorModule::FLevelViewportMenuExtender_SelectedActors::
		CreateRaw(this,&FSuperManagerModule::LevelMenuExtend));
}

TSharedRef<FExtender> FSuperManagerModule::LevelMenuExtend(const TSharedRef<FUICommandList> UICommandList, const TArray<AActor*> SelectedActors)
{
	TSharedRef<FExtender> Extender{MakeShared<FExtender>()};
	
	Extender->AddMenuExtension(
		FName("ActorOptions")	,
		EExtensionHook::Before,
		UICommandList,
		FMenuExtensionDelegate::CreateRaw(this,&FSuperManagerModule::AddLevelMenuEntry)
	);
	
	return Extender;
}

void FSuperManagerModule::AddLevelMenuEntry(FMenuBuilder& MenuBuilder)
{
	MenuBuilder.AddMenuEntry(
		FText::FromString("Lock Actor Section"),
		FText::FromString("let actors can not be selected"),
		FSlateIcon(FSuperManagerStyle::GetStyleSetName(),
			FName("LevelEditor.LockSelection")),
		FExecuteAction::CreateRaw(this,
			&FSuperManagerModule::OnLockActorSectionButtonClicked)
	);
	
	MenuBuilder.AddMenuEntry(
		FText::FromString("UnLock Actor Section"),
		FText::FromString("let actors can be selected"),
		FSlateIcon(FSuperManagerStyle::GetStyleSetName(),
			FName("LevelEditor.UnlockSelection")),
		FExecuteAction::CreateRaw(this,
			&FSuperManagerModule::OnUnlockActorSectionButtonClicked)
	);
}

void FSuperManagerModule::OnLockActorSectionButtonClicked()
{
	if (!GetEditorActorSubsystem()) {return;}
	TArray<AActor*> ActorsSelected=EditorActorSubsystem->GetSelectedLevelActors();
	if (ActorsSelected.Num()==0)
	{
		DebugHeader::ShowMsgDialog(EAppMsgType::Ok,"No Actors selected");
		return;
	}
	
	int32 LockCounter{0};
	FString NameLocked;
	
	for (AActor* SelectedActor: ActorsSelected)
	{
		if (!SelectedActor->ActorHasTag("Locked"))
		{
			SelectedActor->Tags.Add(FName("Locked"));
			LockCounter++;
			NameLocked.Append("\n"+SelectedActor->GetActorLabel());
			EditorActorSubsystem->SetActorSelectionState(SelectedActor,false);
			ActorsLocked.Add(SelectedActor);
		}
	}
	RefreshSceneOutliner();
	DebugHeader::ShowNotifyInfo(FString::FromInt(LockCounter)+
		" Actors locked:"+NameLocked);
}

void FSuperManagerModule::OnUnlockActorSectionButtonClicked()
{
	if (!GetEditorActorSubsystem()) {return;}
	if (ActorsLocked.Num()==0)
	{
		DebugHeader::ShowMsgDialog(EAppMsgType::Ok,"No Actors Locked");
		return;
	}
	
	int32 UnlockedCounter{0};
	FString NameUnlocked;
	
	for (AActor* LockededActor: ActorsLocked)
	{
		LockededActor->Tags.Remove(FName("Locked"));
		UnlockedCounter++;
		NameUnlocked.Append("\n"+LockededActor->GetActorLabel());
	}
	ActorsLocked.Empty();
	
	RefreshSceneOutliner();
	DebugHeader::ShowNotifyInfo(FString::FromInt(UnlockedCounter)+
		" Actors Unlocked:"+NameUnlocked);
}


#pragma endregion

#pragma region SelectionLock
void FSuperManagerModule::InitSelectionLock()
{
	USelection* Selection{GEditor->GetSelectedActors()};
	Selection->SelectObjectEvent.AddRaw(this,&FSuperManagerModule::OnActorSelected);
}

void FSuperManagerModule::OnActorSelected(UObject* SelectedActor)
{
	if (!GetEditorActorSubsystem()) {return;}
	
	AActor* Actor{Cast<AActor>(SelectedActor)};
	if (!Actor || !Actor->IsSelected()) { return; }
	
	if (CheckActorSectionLocked(Actor))
	{
		EditorActorSubsystem->SetActorSelectionState(Actor,false);
		DebugHeader::ShowNotifyInfo(Actor->GetActorLabel()+" locked");
	}
	return;
}

bool FSuperManagerModule::GetEditorActorSubsystem()
{
	if (!EditorActorSubsystem)
	{
		EditorActorSubsystem=GEditor->GetEditorSubsystem<UEditorActorSubsystem>();
	}
	return EditorActorSubsystem!=nullptr;
}

void FSuperManagerModule::RefreshSceneOutliner()
{
	TSharedPtr<ISceneOutliner> FirstSceneOutliner{
		FModuleManager::Get().LoadModuleChecked<FLevelEditorModule>("LevelEditor").
	GetFirstLevelEditor()->GetMostRecentlyUsedSceneOutliner()
	};
	
	if (FirstSceneOutliner.IsValid())
	{
		FirstSceneOutliner->FullRefresh();
	}
}

bool FSuperManagerModule::CheckActorSectionLocked(AActor* SelectedActor)
{
	return SelectedActor->ActorHasTag("Locked");
}


#pragma endregion


#pragma region CustomHotKeys

void FSuperManagerModule::InitCustomHotKeys()
{
	UICommands=MakeShared<FUICommandList>();
	if (!UICommands) {return;}
	
	UICommands->MapAction(
		FSuperManagerUICommands::Get().LockActorSection,
		FExecuteAction::CreateRaw(this,&FSuperManagerModule::OnSelectionActorLockHotKeyPressed)
	);
	
	UICommands->MapAction(
		FSuperManagerUICommands::Get().UnlockActorSection,
		FExecuteAction::CreateRaw(this,&FSuperManagerModule::OnSelectionActorUnlockHotKeyPressed)
	);
}

void FSuperManagerModule::OnSelectionActorLockHotKeyPressed()
{
	OnLockActorSectionButtonClicked();
}

void FSuperManagerModule::OnSelectionActorUnlockHotKeyPressed()
{
	OnUnlockActorSectionButtonClicked();
}

#pragma endregion 

#pragma region CustomDeletionTab



void FSuperManagerModule::RegisterCustomDeletionTab()
{
	FGlobalTabmanager::Get()->RegisterNomadTabSpawner(FName("AdvanceDeletion"),
		FOnSpawnTab::CreateRaw(this,&FSuperManagerModule::OnSpawnAdvanceDeletionTab))
	.SetDisplayName(FText::FromString("Advance Deletion"));
}

void FSuperManagerModule::UnregisterCustomDeletionTab()
{
	FGlobalTabmanager::Get()->UnregisterNomadTabSpawner(FName("AdvanceDeletion"));
}

TSharedRef<SDockTab> FSuperManagerModule::OnSpawnAdvanceDeletionTab(const FSpawnTabArgs&)
{
	DockTab=SNew(SDockTab).TabRole(NomadTab)
		[
			SNew(SAdvancedDeletionTab).AssetDataList(GetSelectedAssetDatas())
		];
		
	DockTab->SetOnTabClosed(SDockTab::FOnTabClosedCallback::CreateRaw(this,
		&FSuperManagerModule::OnTabClosed));
	
	return DockTab.ToSharedRef();
}

void FSuperManagerModule::OnTabClosed(TSharedRef<SDockTab>)
{
	if (DockTab.IsValid())
	{
		DockTab.Reset();
		FolderPathsSelected.Empty();
	}
}


TArray<TSharedPtr<FAssetData>> FSuperManagerModule::GetSelectedAssetDatas()
{
	PreHandleSelectedFolderPaths(FolderPathsSelected);
	UpdateRedirectors();
	
	AssetPackagePaths.Empty();
	TArray<TSharedPtr<FAssetData>> SelectedAssetDatas;
	for (FString FolderPathSelected: FolderPathsSelected)
	{
		for (FString Path: UEditorAssetLibrary::ListAssets(FolderPathSelected))
		{
			if (Path.Contains("/Game/Developers")||
			Path.Contains("/Game/Collections")||
			Path.Contains("/Game/__ExternalActors__")||
			Path.Contains("/Game/__ExternalObjects__"))
			{
				continue;
			}
			
			if (!UEditorAssetLibrary::DoesAssetExist(Path)) {continue;}
			TSharedPtr<FAssetData> SelectedAssetData{
				MakeShared<FAssetData>(
				UEditorAssetLibrary::FindAssetData(Path))
			};
			SelectedAssetDatas.Add(SelectedAssetData);
			AssetPackagePaths.Add(SelectedAssetData.Get()->AssetName,Path);
		}
	}
	return SelectedAssetDatas;
}



bool FSuperManagerModule::DeleteSingleAssetOnAdvancedDeletionTab(const FAssetData& AssetData)
{
	if (ObjectTools::DeleteAssets(TArray<FAssetData>{AssetData})>0)
	{
		UpdateRedirectors();
		return true;
	}
	return false;
}

bool FSuperManagerModule::DeleteAssetsOnAdvancedDeletionTab(const TArray<FAssetData>& AssetDatas)
{
	if (ObjectTools::DeleteAssets(AssetDatas)>0)
	{
		return true;
	}
	UpdateRedirectors();
	return false;
}

void FSuperManagerModule::SyncCBToSelectedAsset(TSharedPtr<FAssetData>& AssetData)
{
	UEditorAssetLibrary::SyncBrowserToObjects(TArray{AssetData->GetObjectPathString()});
}

#pragma endregion




#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FSuperManagerModule, SuperManager)