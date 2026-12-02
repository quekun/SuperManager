// Fill out your copyright notice in the Description page of Project Settings.


#include "AssetActions/QuickAssetAction.h"

#include "AssetToolsModule.h"
#include "DebugHeader.h"
#include "EditorUtilityLibrary.h"
#include "EditorAssetLibrary.h"
#include "AssetRegistry/AssetRegistryModule.h"

void UQuickAssetAction::DuplicateAsset(int32 DuplicateNumber)
{
	if (DuplicateNumber<=0)
	{
		//Print(TEXT("InValid Duplicate Number!"),FColor::Red);
		DebugHeader::ShowMsgDialog(EAppMsgType::Ok, FString("InValid Duplicate Number!"));
		return;
	}
	
	TArray<FAssetData> SelectedAssetsData{UEditorUtilityLibrary::GetSelectedAssetData()};
	
	for (FAssetData& SelectedAssetData : SelectedAssetsData)
	{
		for (int32 i=0;i<DuplicateNumber;i++)
		{
			const FString SourcePath{SelectedAssetData.ObjectPath.ToString()};
			const FString NewAssetName{SelectedAssetData.AssetName.ToString()+"_"+
				FString::FromInt(i+1)};
			const FString NewAssetPath{FPaths::Combine(SelectedAssetData.PackagePath.ToString(),
				NewAssetName) };
			
			if (UEditorAssetLibrary::DuplicateAsset(SourcePath,NewAssetPath))
			{
				UEditorAssetLibrary::SaveAsset(NewAssetName,false);
			}
		}
		//Print(FString::Printf(TEXT("%s successfully duplicated"), *SelectedAssetData.AssetName.ToString()), FColor::Green);
		DebugHeader::ShowNotifyInfo(FString::Printf(TEXT("%s successfully duplicated"),
		                                            *SelectedAssetData.AssetName.ToString()));
	}
}

void UQuickAssetAction::AddPrefix()
{
	TArray<UObject*> SelectedAssets{UEditorUtilityLibrary::GetSelectedAssets()};
	if (SelectedAssets.IsEmpty()) {return;}
	
	for (UObject* SelectedAsset : SelectedAssets)
	{
		if (!SelectedAsset) {continue;}
		
		FString* Prefix{AssetPrefixMap.Find(SelectedAsset->GetClass())};
		if (!Prefix||Prefix->IsEmpty())
		{
			DebugHeader::ShowNotifyInfo((TEXT("Fail to find %s prefix"),*SelectedAsset->GetName()));
			continue;
		}
		
		FString OldName{SelectedAsset->GetName()};
		
		if (OldName.StartsWith(*Prefix) && 
			!OldName.EndsWith(TEXT("_Inst"), ESearchCase::CaseSensitive))
		{
			continue;
		}
		
		if (!OldName.StartsWith(*Prefix))
		{
			OldName.Split(TEXT("_"), nullptr, &OldName);
		}
		
		OldName.RemoveFromEnd(TEXT("_Inst"), ESearchCase::CaseSensitive);
		
		const FString NewName{OldName.StartsWith(*Prefix) ? OldName : (*Prefix + OldName)};

		if (NewName != SelectedAsset->GetName())
		{
			UEditorUtilityLibrary::RenameAsset(SelectedAsset, NewName);
		}
	}
}

void UQuickAssetAction::RemoveUnusedAssets()
{
	TArray<FAssetData> SelectedAssetDatas{UEditorUtilityLibrary::GetSelectedAssetData()};
	TArray<FAssetData> UnusedAssetDatas;
	
	UpdateRedirectors();
	
	for (FAssetData SelectedAssetData : SelectedAssetDatas)
	{
		TArray<FString> ReferenceAsset{
			UEditorAssetLibrary::FindPackageReferencersForAsset(
				SelectedAssetData.ObjectPath.ToString())
		};
		if (!ReferenceAsset.IsEmpty()) {continue;}
		
		UnusedAssetDatas.Add(SelectedAssetData);
	}
	
	if (UnusedAssetDatas.IsEmpty())
	{
		DebugHeader::ShowMsgDialog(EAppMsgType::Ok,TEXT("No Asset unused among selectedAssets"));
		return;
	}
	
	
	int32 DeleteNum{ObjectTools::DeleteAssets(UnusedAssetDatas)};
	DebugHeader::ShowNotifyInfo(FString::Printf(TEXT("Delete %d Unused Assets"),DeleteNum));
}

void UQuickAssetAction::UpdateRedirectors()
{
	TArray<UObjectRedirector*> RedirectorsToUpdate;
	
	FAssetRegistryModule& AssetRegistryModule{
		FModuleManager::Get().LoadModuleChecked<FAssetRegistryModule>(TEXT("AssetRegistry"))
	};
	FARFilter Filter;
	Filter.bRecursivePaths=true;
	Filter.PackagePaths.Emplace("/Game");
	Filter.ClassPaths.Add(UObjectRedirector::StaticClass()->GetClassPathName());
	
	TArray<FAssetData> OutRedirectors;
	AssetRegistryModule.Get().GetAssets(Filter,OutRedirectors);
	for (FAssetData& SelectedAssetData : OutRedirectors)
	{
		if (UObjectRedirector* Redirector{Cast<UObjectRedirector>(SelectedAssetData.GetClass())})
		{
			RedirectorsToUpdate.Add(Redirector);
		}
	}
	
	FAssetToolsModule& AssetToolsModule{
		FModuleManager::Get().LoadModuleChecked<FAssetToolsModule>(TEXT("AssetTools"))
	};
	AssetToolsModule.Get().FixupReferencers(RedirectorsToUpdate);
}



