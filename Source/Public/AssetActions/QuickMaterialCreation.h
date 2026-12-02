// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EditorUtilityWidget.h"
#include "Materials/MaterialExpressionTextureSample.h"
#include "QuickMaterialCreation.generated.h"

/**
 * 
 */
UENUM(BlueprintType)
enum class EChannelPackingType : uint8 
{
	ECPT_NoChannelPacking UMETA(DisplayName="No Channel Packing"),
	ECPT_ARM UMETA(DisplayName="ARM"),
	ECPT_MAX UMETA(DisplayName="Maximum Channel Packing"),
};


UCLASS()
class SUPERMANAGER_API UQuickMaterialCreation : public UEditorUtilityWidget
{
	GENERATED_BODY()
	
#pragma region QuickMaterialCreationCore
	
public:
	UFUNCTION(BlueprintCallable, Category="CreateMaterialFromSelectedTexture")
	void CreateMaterialFromSelectedTexture();
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="CreateMaterialFromSelectedTexture")
	bool bCustomMaterialName{true};
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="CreateMaterialFromSelectedTexture")
	bool bCreateMaterialInstance{false};
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite,
		Category="CreateMaterialFromSelectedTexture",
		meta=(EditCondition="bCustomMaterialName"))
	FString MaterialName{"M_"};

#pragma endregion 
	
#pragma region QuickMaterialCreation
	bool ProcessSelectedAssetDatas(const TArray<FAssetData>& SelectedAssetDatas,
		TArray<UTexture2D*>& OutTextures,FString& MaterialPackagePath);
	
	bool CheckMaterialNameUsed(const FString& MaterialPackagePath);
	
	UMaterial* CreateMaterialAsset(const FString& InMaterialName,
		const FString& InMaterialPackagePath);
	
	UMaterialInstanceConstant* CreateMaterialInstanceAsset(UMaterial* InMaterial,
		FString& InMaterialInstanceName,
		FString& InMaterialInstancePackagePath);
	
#pragma endregion
	
#pragma region SupportedTextureNames
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category = "Supported Texture Names")
	TArray<FString> BaseColorName = {
		TEXT("_BaseColor"),
		TEXT("_Albedo"),
		TEXT("_Diffuse"),
		TEXT("_diff")
		};
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category = "Supported Texture Names")
	TArray<FString> MetallicName = {
		TEXT("_Metallic"),
		TEXT("_metal")
		};

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category = "Supported Texture Names")
	TArray<FString> RoughnessName = {
		TEXT("_Roughness"),
		TEXT("_RoughnessMap"),
		TEXT("_rough")
		};
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category = "Supported Texture Names")
	TArray<FString> NormalName = {
		TEXT("_Normal"),
		TEXT("_NormalMap"),
		TEXT("_nor")
		};
	              
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category = "Supported Texture Names")
	TArray<FString> AmbientOcclusionName = {
		TEXT("_AmbientOcclusion"),
		TEXT("_AmbientOcclusionMap"),
		TEXT("_AO")
		};
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category = "Supported Texture Names")
	TArray<FString> ARMName = {
		TEXT("_arm"),
		TEXT("_OcclusionRoughnessMetallic"),
		TEXT("_ORM")
	};
	
#pragma endregion
	
#pragma region CreateMaterialNodesAndConnections
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="CreateMaterialFromSelectedTexture")
	EChannelPackingType ChannelPackingType{EChannelPackingType::ECPT_NoChannelPacking};
	
	UMaterialExpressionTextureSample* Default_CreateMaterialNode(UMaterial* Material,UTexture2D* SelectedTexture,uint32& PinsCounter);
	UMaterialExpressionTextureSample* ARM_CreateMaterialNode(UMaterial* Material,UTexture2D* SelectedTexture,uint32& PinsConnectCounter);
	
	bool TryConnectBaseColorPin(UMaterial* Material,UMaterialExpressionTextureSample* TextureSampleNode,UTexture2D* SelectedTexture);
	bool TryConnectMetallicPin(UMaterial* Material,UMaterialExpressionTextureSample* TextureSampleNode,UTexture2D* SelectedTexture);
	bool TryConnectRoughnessPin(UMaterial* Material,UMaterialExpressionTextureSample* TextureSampleNode,UTexture2D* SelectedTexture);
	bool TryConnectNormalPin(UMaterial* Material,UMaterialExpressionTextureSample* TextureSampleNode,UTexture2D* SelectedTexture);
	bool TryConnectAmbientOcclusionPin(UMaterial* Material,UMaterialExpressionTextureSample* TextureSampleNode,UTexture2D* SelectedTexture);
	bool TryConnectARMPin(UMaterial* Material,UMaterialExpressionTextureSample* TextureSampleNode,UTexture2D* SelectedTexture);
#pragma endregion
};


