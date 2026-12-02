// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "ISceneOutlinerColumn.h"
#include "Modules/ModuleManager.h"

class UEditorActorSubsystem;

class FSuperManagerModule : public IModuleInterface
{
public:

	/** IModuleInterface implementation */
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
	
#pragma region SceneOutlinerColumnExtension
	
	void InitSceneOutlinerColumnExtension();
	
	void ProcessRowWidgetStateChange(ECheckBoxState NewState,
	AActor* ActorToChangeCheckState);
	
	TSharedRef<ISceneOutlinerColumn> OnCreateSceneOutlinerColumn(ISceneOutliner& SceneOutliner);
#pragma endregion 
	
#pragma region CBMenuExtension
	
private:
	void InitCBMenuExtension();
	
	TSharedRef<FExtender> CBMenuExtend(const TArray<FString>& SelectedPaths);
	
	void AddCBMenuEntry(FMenuBuilder& MenuBuilder);
	
	void OnDeleteUnusedAssetsBottonClicked();
	
	void OnDeleteEmptyFilesBottonClicked();
	
	void OnAdvancedDeletionBottonClicked();
	
	void UpdateRedirectors();
	
	TArray<FString> FolderPathsSelected;
	
	void PreHandleSelectedFolderPaths(TArray<FString>& SelectedPaths);
	
	TArray<TSharedPtr<FAssetData>> GetSelectedAssetDatas();
	
#pragma endregion
	
#pragma region LevelMenuExtension
	void InitLevelMenuExtension();
	
	TSharedRef<FExtender> LevelMenuExtend(const TSharedRef<FUICommandList> UICommandList,
		const TArray<AActor*> SelectedActors);
	
	void AddLevelMenuEntry(FMenuBuilder& MenuBuilder);
	
	void OnLockActorSectionButtonClicked();
	void OnUnlockActorSectionButtonClicked();
	
	TArray<AActor*> ActorsLocked;
#pragma endregion
	
#pragma region SelectionLock
	void InitSelectionLock();
	
	void OnActorSelected(UObject* SelectedActor);
	
	UEditorActorSubsystem* EditorActorSubsystem{nullptr};
	
	bool GetEditorActorSubsystem();
	
	void RefreshSceneOutliner();
public:
	bool CheckActorSectionLocked(AActor* SelectedActor);
	
#pragma endregion
	
	
#pragma region CustomHotKeys
	
private:
	TSharedPtr<FUICommandList> UICommands;
	
	void InitCustomHotKeys();
	
	void OnSelectionActorLockHotKeyPressed();
	void OnSelectionActorUnlockHotKeyPressed();
#pragma endregion
	
	
#pragma region RowForComboBox
	TMultiMap<FName,FString> AssetPackagePaths;
	
public:
	void SyncCBToSelectedAsset(TSharedPtr<FAssetData>& AssetData);
#pragma endregion	
	
	
#pragma region CustomDeletionTab
private:
	void RegisterCustomDeletionTab();
	void UnregisterCustomDeletionTab();
	TSharedRef<SDockTab> OnSpawnAdvanceDeletionTab(const FSpawnTabArgs&);
	
	//prevent list asset when click but not press in CB ,instead in ToolsMenu
	void OnTabClosed(TSharedRef<SDockTab>);
	
	TSharedPtr<SDockTab> DockTab;
public:
	bool DeleteSingleAssetOnAdvancedDeletionTab(const FAssetData& AssetData);
	bool DeleteAssetsOnAdvancedDeletionTab(const TArray<FAssetData>& AssetDatas);
#pragma endregion
	
#pragma region ComboBox
public:
	void FilterUnusedAssets(const TArray<TSharedPtr<FAssetData >>& StoredAssetDatas,
		TArray<TSharedPtr<FAssetData >>& AssetDatasToList);
	
	void ShowSameNameAssets(const TArray<TSharedPtr<FAssetData >>& StoredAssetDatas,
		TArray<TSharedPtr<FAssetData >>& AssetDatasToList);
	
#pragma endregion 
};
