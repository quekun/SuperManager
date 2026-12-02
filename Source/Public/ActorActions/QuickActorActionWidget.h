// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EditorUtilityWidget.h"
#include "Subsystems/EditorActorSubsystem.h"
#include "QuickActorActionWidget.generated.h"

/**
 * 
 */
UENUM(BlueprintType)
enum EDuplicationAxis
{
	EDA_XAxis UMETA(DisplayName="X_Axis"),
	EDA_YAxis UMETA(DisplayName="Y_Axis"),
	EDA_ZAxis UMETA(DisplayName="Z_Axis")
};


UCLASS()
class SUPERMANAGER_API UQuickActorActionWidget : public UEditorUtilityWidget
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable, Category="ActorBatchSelect")
	void SelectAllActorsWithSimilarName();
	
	UFUNCTION(BlueprintCallable, Category="ActorBatchDuplication")
	void DuplicateSelectedActors();
	
	UFUNCTION(BlueprintCallable, Category="ActorBatchRandRotate")
	void RandRotateSelectedActors();
	
	UFUNCTION(BlueprintCallable, Category="ActorBatchRandLocation")
	void RandLocateSelectedActors();

	UFUNCTION(BlueprintCallable, Category="ActorBatchRandScale")
	void RandScaleSelectedActors();
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="ActorBatchSelect")
	TEnumAsByte<ESearchCase::Type> SearchCase;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="ActorBatchDuplication")
	TEnumAsByte<EDuplicationAxis> DuplicationAxis;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="ActorBatchDuplication")
	int32 DuplicateNumber{5};
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="ActorBatchDuplication")
	float DuplicateOffset{500.f};
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="ActorBatchRandRotate")
	bool bUseYawRotation{true};
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="ActorBatchRandRotate")
	bool bUseRollRotation{true};
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="ActorBatchRandRotate")
	bool bUsePitchRotation{true};
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="ActorBatchRandRotate",meta=(EditCondition="bUseYawRotation"))
	FVector2D  YawRotationRange{-180.f,180.f};
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="ActorBatchRandRotate",meta=(EditCondition="bUseRollRotation"))
	FVector2D  RollRotationRange{-180.f,180.f};
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="ActorBatchRandRotate",meta=(EditCondition="bUsePitchRotation"))
	FVector2D  PitchRotationRange{-180.f,180.f};
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="ActorBatchRandLocation")
	bool bUseXLocation{true};

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="ActorBatchRandLocation")
	bool bUseYLocation{true};

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="ActorBatchRandLocation")
	bool bUseZLocation{true};

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="ActorBatchRandLocation",meta=(EditCondition="bUseXLocation"))
	FVector2D XLocationRange{-200.f,200.f};

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="ActorBatchRandLocation",meta=(EditCondition="bUseYLocation"))
	FVector2D YLocationRange{-200.f,200.f};

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="ActorBatchRandLocation",meta=(EditCondition="bUseZLocation"))
	FVector2D ZLocationRange{-200.f,200.f};
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="ActorBatchRandScale")
	bool bUseXScale{true};

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="ActorBatchRandScale")
	bool bUseYScale{true};

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="ActorBatchRandScale")
	bool bUseZScale{true};

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="ActorBatchRandScale",meta=(EditCondition="bUseXScale"))
	FVector2D XScaleRange{-1.f,1.f};

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="ActorBatchRandScale",meta=(EditCondition="bUseYScale"))
	FVector2D YScaleRange{-1.f,1.f};

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="ActorBatchRandScale",meta=(EditCondition="bUseZScale"))
	FVector2D ZScaleRange{-1.f,1.f};
	
private:
	UPROPERTY()
	UEditorActorSubsystem* EditorActorSubsystem;
	
	bool GetEditorActorSubsystem();
};
