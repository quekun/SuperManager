// Fill out your copyright notice in the Description page of Project Settings.


#include "AssetActions/QuickMaterialCreation.h"

#include "AssetToolsModule.h"
#include "DebugHeader.h"
#include "EditorAssetLibrary.h"
#include "EditorUtilityLibrary.h"
#include "Factories/MaterialFactoryNew.h"
#include "Factories/MaterialInstanceConstantFactoryNew.h"
#include "Materials/MaterialInstanceConstant.h"

#pragma region QuickMaterialCreationCore

void UQuickMaterialCreation::CreateMaterialFromSelectedTexture()
{
	if (bCustomMaterialName)
	{
		if (MaterialName.IsEmpty()||MaterialName=="M_")
		{
			DebugHeader::ShowMsgDialog(EAppMsgType::Ok,"Please enter valid material name");
			return;
		}
	}
	
	
	TArray<FAssetData> SelectedAssetDatas{UEditorUtilityLibrary::GetSelectedAssetData()};
	TArray<UTexture2D*> OutTextures;
	FString MaterialPackagePath;
	
	if (!ProcessSelectedAssetDatas(SelectedAssetDatas,OutTextures,
		MaterialPackagePath)) {return;}
	
	if (!CheckMaterialNameUsed(MaterialPackagePath)) {return;}
		
	UMaterial* CreatedMaterial{CreateMaterialAsset(MaterialName,MaterialPackagePath)};
	if (!CreatedMaterial)
	{
		DebugHeader::ShowMsgDialog(EAppMsgType::Ok,"Fail to create material");
		return;
	}
	uint32 PinsConnectCounter{0};
	for (UTexture2D* SelectedTexture : OutTextures)
	{
		if (!SelectedTexture) {continue;}
		switch (ChannelPackingType)
		{
		case EChannelPackingType::ECPT_NoChannelPacking:
			Default_CreateMaterialNode(CreatedMaterial,SelectedTexture,
				PinsConnectCounter);
			break;
		case EChannelPackingType::ECPT_ARM:
			ARM_CreateMaterialNode(CreatedMaterial,SelectedTexture,
				PinsConnectCounter);
			break;
		case EChannelPackingType::ECPT_MAX:
			break;
		}
		
	}
	PinsConnectCounter?
	DebugHeader::ShowNotifyInfo("Successfully create "+
		FString::FromInt(PinsConnectCounter)+" MaterialNodes"):
	DebugHeader::ShowNotifyInfo("Fail to create any MaterialNode");
	
	if (bCreateMaterialInstance)
	{
		CreateMaterialInstanceAsset(CreatedMaterial,MaterialName,MaterialPackagePath);
	}
	
	MaterialName="M_";
}
#pragma endregion

#pragma region QuickMaterialCreation

bool UQuickMaterialCreation::ProcessSelectedAssetDatas(const TArray<FAssetData>& SelectedAssetDatas,
	TArray<UTexture2D*>& OutTextures, FString& MaterialPackagePath)
{
	if (SelectedAssetDatas.IsEmpty())
	{
		DebugHeader::ShowMsgDialog(EAppMsgType::Ok,"No Assets selected");
		return false;
	}
	bool bMaterialNameSeted{false};
	for (const FAssetData& SelectedAssetData : SelectedAssetDatas)
	{
		UObject* SelectedAsset{SelectedAssetData.GetAsset()};
		UTexture2D* SelectedTexture{Cast<UTexture2D>(SelectedAsset)};
		if (!SelectedTexture)
		{
			DebugHeader::ShowMsgDialog(EAppMsgType::Ok,"Please select only texture");
			return false;
		}
		
		OutTextures.Add(SelectedTexture);
		
		if (MaterialPackagePath.IsEmpty())
		{
			MaterialPackagePath=SelectedAssetData.PackagePath.ToString();
		}
		if (!bCustomMaterialName&&!bMaterialNameSeted)
		{
			MaterialName=SelectedAssetData.AssetName.ToString();
			MaterialName.RemoveFromStart("T_");
			MaterialName.InsertAt(0,"M_");
			
			bCustomMaterialName=true;
		}
	}
	return true;
}

bool UQuickMaterialCreation::CheckMaterialNameUsed(const FString& MaterialPackagePath)
{
	for (const FString& AssetPath:UEditorAssetLibrary::ListAssets(MaterialPackagePath))
	{
		if (FPaths::GetBaseFilename(AssetPath)==MaterialName)
		{
			DebugHeader::ShowMsgDialog(EAppMsgType::Ok,"Exsist same name asset in "+MaterialPackagePath);
			return false;
		}
	}
	return true;
}

UMaterial* UQuickMaterialCreation::CreateMaterialAsset(const FString& InMaterialName, const FString& InMaterialPackagePath)
{
	return Cast<UMaterial>(
		FModuleManager::Get().LoadModuleChecked<FAssetToolsModule>("AssetTools").Get().
	CreateAsset(InMaterialName,InMaterialPackagePath,UMaterial::StaticClass(),
		NewObject<UMaterialFactoryNew>())
	);
}

UMaterialInstanceConstant* UQuickMaterialCreation::CreateMaterialInstanceAsset(UMaterial* InMaterial,
	FString& InMaterialInstanceName,FString& InMaterialInstancePackagePath)
{
	InMaterialInstanceName.RemoveFromStart("M_");
	InMaterialInstanceName.InsertAt(0,"MI_");
	
	UMaterialInstanceConstant* CreatedMI{Cast<UMaterialInstanceConstant>(
		FModuleManager::Get().LoadModuleChecked<FAssetToolsModule>("AssetTools").
		Get().CreateAsset(InMaterialInstanceName,InMaterialInstancePackagePath,
		UMaterialInstanceConstant::StaticClass(),
		NewObject<UMaterialInstanceConstantFactoryNew>()))
	};
	if (CreatedMI)
	{
		CreatedMI->SetParentEditorOnly(InMaterial);
		CreatedMI->PostEditChange();
		InMaterial->PostEditChange();
	}
	return nullptr;
}


UMaterialExpressionTextureSample* UQuickMaterialCreation::Default_CreateMaterialNode(
	UMaterial* Material,UTexture2D* SelectedTexture, uint32& PinsConnectCounter)
{
	
	UMaterialExpressionTextureSample* TextureSampleNode{Cast
			<UMaterialExpressionTextureSample>(NewObject
				<UMaterialExpressionTextureSample>(Material))
		};
		
	if (!TextureSampleNode) {return nullptr;}
	
	if (!Material->HasBaseColorConnected())
	{
		if (TryConnectBaseColorPin(Material,TextureSampleNode,SelectedTexture))
		{
			PinsConnectCounter++;
		}
	}
	
	if (!Material->HasMetallicConnected())
	{
		if (TryConnectMetallicPin(Material,TextureSampleNode,SelectedTexture))
		{
			PinsConnectCounter++;;
		}
	}
	
	if (!Material->HasRoughnessConnected())
	{
		if (TryConnectRoughnessPin(Material,TextureSampleNode,SelectedTexture))
		{
			PinsConnectCounter++;
		}
	}
	if (!Material->HasNormalConnected())
	{
		if (TryConnectNormalPin(Material,TextureSampleNode,SelectedTexture))
		{
			PinsConnectCounter++;
		}
	}
	if (!Material->HasAmbientOcclusionConnected())
	{
		if (TryConnectAmbientOcclusionPin(Material,TextureSampleNode,SelectedTexture))
		{
			PinsConnectCounter++;
		}
	}
	
	return TextureSampleNode;
}

UMaterialExpressionTextureSample* UQuickMaterialCreation::ARM_CreateMaterialNode(UMaterial* Material,
	UTexture2D* SelectedTexture, uint32& PinsConnectCounter)
{
	UMaterialExpressionTextureSample* TextureSampleNode{Cast
			<UMaterialExpressionTextureSample>(NewObject
				<UMaterialExpressionTextureSample>(Material))
		};
		
	if (!TextureSampleNode) {return nullptr;}
	
	if (!Material->HasBaseColorConnected())
	{
		if (TryConnectBaseColorPin(Material,TextureSampleNode,SelectedTexture))
		{
			PinsConnectCounter++;
		}
	}
	
	if (!Material->HasNormalConnected())
	{
		if (TryConnectNormalPin(Material,TextureSampleNode,SelectedTexture))
		{
			PinsConnectCounter++;
		}
	}
	
	if (!Material->HasMetallicConnected())
	{
		if (TryConnectARMPin(Material,TextureSampleNode,SelectedTexture))
		{
			PinsConnectCounter+=3;
		}
	}
	return TextureSampleNode;
}

bool UQuickMaterialCreation::TryConnectBaseColorPin(UMaterial* Material,
                                                    UMaterialExpressionTextureSample* TextureSampleNode, UTexture2D* SelectedTexture)
{
	for (const FString& TextureName:BaseColorName)
	{
		if (SelectedTexture->GetName().Contains(TextureName))
		{
			TextureSampleNode->Texture=SelectedTexture;
			Material->GetExpressionCollection().Expressions.Add(TextureSampleNode);
	
			Material->GetEditorOnlyData()->BaseColor.Expression=TextureSampleNode;
			Material->PostEditChange();
			TextureSampleNode->MaterialExpressionEditorX-=600.f;
	
			Material->PostEditChange();
			return true;
		}
	}
	return false;
}

bool UQuickMaterialCreation::TryConnectMetallicPin(UMaterial* Material,
	UMaterialExpressionTextureSample* TextureSampleNode, UTexture2D* SelectedTexture)
{
	for (const FString& TextureName:MetallicName)
	{
		if (SelectedTexture->GetName().Contains(TextureName))
		{
			SelectedTexture->CompressionSettings=TextureCompressionSettings::TC_Default;
			SelectedTexture->SRGB=false;
			SelectedTexture->PostEditChange();
	
			TextureSampleNode->Texture=SelectedTexture;
			Material->GetExpressionCollection().Expressions.Add(TextureSampleNode);
			Material->GetEditorOnlyData()->Metallic.Expression=TextureSampleNode;
			Material->PostEditChange();
	
			TextureSampleNode->SamplerType=EMaterialSamplerType::SAMPLERTYPE_LinearColor;
			TextureSampleNode->MaterialExpressionEditorX-=600.f;
			TextureSampleNode->MaterialExpressionEditorY+=240.f;
	
			return true;
		}
	}
	return false;
}



bool UQuickMaterialCreation::TryConnectRoughnessPin(UMaterial* Material,
	UMaterialExpressionTextureSample* TextureSampleNode, UTexture2D* SelectedTexture)
{
	for (const FString& TextureName:RoughnessName)
	{
		if (SelectedTexture->GetName().Contains(TextureName))
		{
			SelectedTexture->CompressionSettings=TextureCompressionSettings::TC_Default;
			SelectedTexture->SRGB=false;
			SelectedTexture->PostEditChange();
	
			TextureSampleNode->Texture=SelectedTexture;
			Material->GetExpressionCollection().Expressions.Add(TextureSampleNode);
			Material->GetEditorOnlyData()->Roughness.Expression=TextureSampleNode;
			Material->PostEditChange();
	
			TextureSampleNode->SamplerType=EMaterialSamplerType::SAMPLERTYPE_LinearColor;
			TextureSampleNode->MaterialExpressionEditorX-=600.f;
			TextureSampleNode->MaterialExpressionEditorY+=480.f;
	
			return true;
		}
	}
	return false;
}

bool UQuickMaterialCreation::TryConnectNormalPin(UMaterial* Material,
	UMaterialExpressionTextureSample* TextureSampleNode, UTexture2D* SelectedTexture)
{
	for (const FString& TextureName:NormalName)
	{
		if (SelectedTexture->GetName().Contains(TextureName))
		{
			TextureSampleNode->Texture=SelectedTexture;
			Material->GetExpressionCollection().Expressions.Add(TextureSampleNode);
			Material->GetEditorOnlyData()->Normal.Expression=TextureSampleNode;
			Material->PostEditChange();
	
			TextureSampleNode->SamplerType=EMaterialSamplerType::SAMPLERTYPE_Normal;
			TextureSampleNode->MaterialExpressionEditorX-=600.f;
			TextureSampleNode->MaterialExpressionEditorY+=720.f;
	
			return true;
		}
	}
	return false;
}

bool UQuickMaterialCreation::TryConnectAmbientOcclusionPin(UMaterial* Material, UMaterialExpressionTextureSample* TextureSampleNode,
	UTexture2D* SelectedTexture)
{
	for (const FString& TextureName:AmbientOcclusionName)
	{
		if (SelectedTexture->GetName().Contains(TextureName))
		{
			SelectedTexture->CompressionSettings=TextureCompressionSettings::TC_Default;
			SelectedTexture->SRGB=false;
			SelectedTexture->PostEditChange();
	
			TextureSampleNode->Texture=SelectedTexture;
			Material->GetExpressionCollection().Expressions.Add(TextureSampleNode);
			Material->GetEditorOnlyData()->AmbientOcclusion.Expression=TextureSampleNode;
			Material->PostEditChange();
	
			TextureSampleNode->SamplerType=EMaterialSamplerType::SAMPLERTYPE_LinearColor;
			TextureSampleNode->MaterialExpressionEditorX-=600.f;
			TextureSampleNode->MaterialExpressionEditorY+=960.f;
	
			return true;
		}
	}
	return false;
}

bool UQuickMaterialCreation::TryConnectARMPin(UMaterial* Material, UMaterialExpressionTextureSample* TextureSampleNode,
	UTexture2D* SelectedTexture)
{
	for (const FString& TextureName:ARMName)
	{
		if (SelectedTexture->GetName().Contains(TextureName))
		{
			SelectedTexture->CompressionSettings = TextureCompressionSettings::TC_Masks;
			SelectedTexture->SRGB = false;
			SelectedTexture->PostEditChange();
	
			TextureSampleNode->Texture = SelectedTexture;
			TextureSampleNode->SamplerType = EMaterialSamplerType::SAMPLERTYPE_Masks;
			TextureSampleNode->MaterialExpressionEditorX -= 600.f;
			TextureSampleNode->MaterialExpressionEditorY += 240.f;
	
			Material->GetExpressionCollection().Expressions.Add(TextureSampleNode);
			Material->GetEditorOnlyData()->AmbientOcclusion.Connect(1, TextureSampleNode);
			Material->GetEditorOnlyData()->Roughness.Connect(2, TextureSampleNode);
			Material->GetEditorOnlyData()->Metallic.Connect(3, TextureSampleNode);
	
			Material->PostEditChange();
			return true;
		}
	}
	return false;
}

#pragma endregion 
