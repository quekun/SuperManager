#pragma once
#include "Framework/Notifications/NotificationManager.h"
#include "Widgets/Notifications/SNotificationList.h"

namespace DebugHeader
{
	static  void Print(const FString& Message,const FColor& Color)
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1,3.f, Color,Message);
		}
	}

	static void PrintLog(const FString& Message)
	{
		UE_LOG(LogTemp,Warning,TEXT("%s"),*Message);
	}

	static EAppReturnType::Type ShowMsgDialog(EAppMsgType::Type MsgType,const FString& Message,bool bShowMsgAsWarning=true)
	{
		if (bShowMsgAsWarning)
		{
			return FMessageDialog::Open(MsgType,FText::FromString(Message),FText::FromString("Warning"));
		}
		else
		{
			return FMessageDialog::Open(MsgType,FText::FromString(Message));
		}
	}

	static void ShowNotifyInfo(const FString& Message)
	{
		FNotificationInfo Info{FText::FromString(Message)};
		Info.bUseLargeFont=true;
		Info.FadeOutDuration=7.f;
	
		FSlateNotificationManager::Get().AddNotification(Info);
	}
}




