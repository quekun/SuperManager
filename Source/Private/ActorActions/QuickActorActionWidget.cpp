// Fill out your copyright notice in the Description page of Project Settings.


#include "ActorActions/QuickActorActionWidget.h"

#include "DebugHeader.h"
#include "EngineUtils.h"

void UQuickActorActionWidget::SelectAllActorsWithSimilarName()
{
	if (!GetEditorActorSubsystem()) {return;}
	
	TArray<AActor*> SelectedActors{EditorActorSubsystem->GetSelectedLevelActors()};
	if (SelectedActors.Num()==0)
	{
		DebugHeader::ShowNotifyInfo("No Actors selected.");
		return;
	}
	if (SelectedActors.Num()>1)
	{
		DebugHeader::ShowNotifyInfo("please only select one Actor");
		return;
	}
	
	FString ActorName{SelectedActors[0]->GetActorLabel()};
	FString NameToSearch{ActorName.LeftChop(4)};
	
	uint32 SelectedActorNum{0};
	TArray<AActor*> AllActors{EditorActorSubsystem->GetAllLevelActors()};
	
	for (AActor* Actor: AllActors)
	{
		if (Actor->GetActorLabel().Contains(NameToSearch,SearchCase))
		{
			EditorActorSubsystem->SetActorSelectionState(Actor,true);\
			SelectedActorNum++;
		}
	}
	DebugHeader::ShowNotifyInfo(FString::FromInt(SelectedActorNum)+
		" Selected Actors");
}

void UQuickActorActionWidget::DuplicateSelectedActors()
{
	if (!GetEditorActorSubsystem()) {return;}
	
	TArray<AActor*> SelectedActors{EditorActorSubsystem->GetSelectedLevelActors()};
	if (SelectedActors.Num()==0)
	{
		DebugHeader::ShowNotifyInfo("No Actors selected.");
		return;
	}
	
	if (DuplicateNumber<=0||DuplicateOffset==0)
	{
		DebugHeader::ShowNotifyInfo("Please choose valid DuplicateNumber or DuplicateOffset");
		return;
	}
	
	int32 DuplicateCounter{0};
	
	FVector Offset = FVector::ZeroVector;

	switch (DuplicationAxis)
	{
	case EDA_XAxis:
		Offset = FVector(DuplicateOffset, 0.f, 0.f);
		break;
	case EDA_YAxis:
		Offset = FVector(0.f, DuplicateOffset, 0.f);
		break;
	case EDA_ZAxis:
		Offset = FVector(0.f, 0.f, DuplicateOffset);
		break;
	default:
		break;
	}

	for (int i=0;i<DuplicateNumber;++i)
	{
		for (AActor* Actor: EditorActorSubsystem->
			DuplicateActors(SelectedActors,SelectedActors[0]->GetWorld(),(i+1)*Offset))
		{
			if (!Actor) {continue;}
			EditorActorSubsystem->SetActorSelectionState(Actor,true);
			DuplicateCounter++;
		}
	}
	DebugHeader::ShowNotifyInfo("Duplicate Actors: "+
		FString::FromInt(DuplicateNumber));
}

void UQuickActorActionWidget::RandRotateSelectedActors()
{
	if (!GetEditorActorSubsystem()) {return;}
	
	TArray<AActor*> SelectedActors{EditorActorSubsystem->GetSelectedLevelActors()};
	if (SelectedActors.Num()==0)
	{
		DebugHeader::ShowNotifyInfo("No Actors selected.");
		return;
	}
	
	if (bUseYawRotation)
	{
		for (AActor* SelectedActor: SelectedActors)
		{
			FRotator ActorRotation{SelectedActor->GetActorRotation()};
			SelectedActor->SetActorRotation(ActorRotation+
	FRotator(0,FMath::RandRange(YawRotationRange.X,
		YawRotationRange.Y),0));
		}
	}
	if (bUsePitchRotation)
	{
		for (AActor* SelectedActor: SelectedActors)
		{
			FRotator ActorRotation{SelectedActor->GetActorRotation()};
			SelectedActor->SetActorRotation(ActorRotation+
	FRotator(FMath::RandRange(PitchRotationRange.X,
		PitchRotationRange.Y),0,0));
		}
	}
	if (bUseRollRotation)
	{
		for (AActor* SelectedActor: SelectedActors)
		{
			FRotator ActorRotation{SelectedActor->GetActorRotation()};
			SelectedActor->SetActorRotation(ActorRotation+
	FRotator(0,0,FMath::RandRange(RollRotationRange.X,
		RollRotationRange.Y)));
		}
	}
}

void UQuickActorActionWidget::RandLocateSelectedActors()
{
	if (!GetEditorActorSubsystem()) {return;}

	TArray<AActor*> SelectedActors{EditorActorSubsystem->GetSelectedLevelActors()};
	if (SelectedActors.Num()==0)
	{
		DebugHeader::ShowNotifyInfo("No Actors selected.");
		return;
	}

	if (bUseXLocation)
	{
		for (AActor* SelectedActor: SelectedActors)
		{
			FVector ActorLocation{SelectedActor->GetActorLocation()};
			SelectedActor->SetActorLocation(ActorLocation+
				FVector(FMath::RandRange(XLocationRange.X,
					XLocationRange.Y),0.f,0.f));
		}
	}
	if (bUseYLocation)
	{
		for (AActor* SelectedActor: SelectedActors)
		{
			FVector ActorLocation{SelectedActor->GetActorLocation()};
			SelectedActor->SetActorLocation(ActorLocation+
				FVector(0.f,FMath::RandRange(YLocationRange.X,
					YLocationRange.Y),0.f));
		}
	}
	if (bUseZLocation)
	{
		for (AActor* SelectedActor: SelectedActors)
		{
			FVector ActorLocation{SelectedActor->GetActorLocation()};
			SelectedActor->SetActorLocation(ActorLocation+
				FVector(0.f,0.f,FMath::RandRange(ZLocationRange.X,
					ZLocationRange.Y)));
		}
	}
}

void UQuickActorActionWidget::RandScaleSelectedActors()
{
	if (!GetEditorActorSubsystem()) {return;}

	TArray<AActor*> SelectedActors{EditorActorSubsystem->GetSelectedLevelActors()};
	if (SelectedActors.Num()==0)
	{
		DebugHeader::ShowNotifyInfo("No Actors selected.");
		return;
	}

	if (bUseXScale)
	{
		for (AActor* SelectedActor: SelectedActors)
		{
			FVector ActorScale{SelectedActor->GetActorScale3D()};
			ActorScale.X *= FMath::RandRange(XScaleRange.X, XScaleRange.Y);
			SelectedActor->SetActorScale3D(ActorScale);
		}
	}
	if (bUseYScale)
	{
		for (AActor* SelectedActor: SelectedActors)
		{
			FVector ActorScale{SelectedActor->GetActorScale3D()};
			ActorScale.Y *= FMath::RandRange(YScaleRange.X, YScaleRange.Y);
			SelectedActor->SetActorScale3D(ActorScale);
		}
	}
	if (bUseZScale)
	{
		for (AActor* SelectedActor: SelectedActors)
		{
			FVector ActorScale{SelectedActor->GetActorScale3D()};
			ActorScale.Z *= FMath::RandRange(ZScaleRange.X, ZScaleRange.Y);
			SelectedActor->SetActorScale3D(ActorScale);
		}
	}
}

bool UQuickActorActionWidget::GetEditorActorSubsystem()
{
	if (!EditorActorSubsystem)
	{
		EditorActorSubsystem=GEditor->GetEditorSubsystem<UEditorActorSubsystem>();
	}
	return EditorActorSubsystem!=nullptr;
}
