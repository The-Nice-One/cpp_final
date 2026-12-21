// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Framework/Application/IInputProcessor.h"
#include "Framework/Application/SlateApplication.h"
#include "Misc/Char.h"
#include "Components/RichTextBlock.h"
#include <vector>
#include <iostream>
#include "ChatBox.generated.h"

using namespace std;

// https://dev.epicgames.com/documentation/unreal-engine/tmap?application_version=4.27&lang=en-US
// learned that unreal has its own version of collection types, so prob best to use them :)
static TMap<FKey, TPair<TCHAR, TCHAR>> MAPPINGS;


/**
 * 
 */
UCLASS()
class MYPROJECT_API UChatBox : public UUserWidget
{
	GENERATED_BODY()
	
    public:
        bool isEditable = false;
	    void UpdateRichText(const FText& NewText);

	   void AppendCharacter(TCHAR InChar);
	    void HandleBackspace();

    protected:
	    virtual void NativeConstruct() override;
	    virtual void NativeDestruct() override;

	    UPROPERTY(meta = (BindWidget))
	    URichTextBlock* RichTextBlockWidget;

    private:
        // Input Processor is used by the RichTextWidget to make the widget into a textbox
	    TSharedPtr<class CharInputProcessorHelper> InputProcessor;
	    FString CurrentRawText;
};

// Reference Used: https://dev.epicgames.com/community/learning/tutorials/KPr1/handling-input-in-ui-only-mode-a-comprehensive-guide-for-unreal-engine-developers?locale=ja-jp
class CharInputProcessorHelper : public IInputProcessor
{
public:
	CharInputProcessorHelper(UChatBox* InOwnerWidget)
		: OwnerWidget(InOwnerWidget)
	{
	}

	virtual void Tick(const float DeltaTime, FSlateApplication& SlateApp, TSharedRef<ICursor> Cursor) override {}

    virtual bool HandleKeyDownEvent(FSlateApplication& SlateApp, const FKeyEvent& InKeyEvent) override
    {
        if (!OwnerWidget.IsValid())
        {
            return false;
        }
        

        const FKey Key = InKeyEvent.GetKey();

        // toggles if the chatbox is editable, also prevents the input processor from eating all input 
        if (Key == EKeys::Tab) {
            OwnerWidget->Visibility = ESlateVisibility::Hidden;
            OwnerWidget->isEditable = !OwnerWidget->isEditable;
        }

        if (!OwnerWidget->isEditable) {
            return false;
        }

        if (Key == EKeys::BackSpace)
        {
            OwnerWidget->HandleBackspace();
            return true;
        }

        // Ignore shortcuts and commands
        if (InKeyEvent.IsControlDown() || InKeyEvent.IsAltDown() || InKeyEvent.IsCommandDown())
        {
            return false;
        }

        // first check if the key is a symbol
        bool bShift = InKeyEvent.IsShiftDown();

        if (TPair<TCHAR, TCHAR>* SymbolPair = MAPPINGS.Find(Key))
        {
            // using conditional operator for simplicty, resolves the key code to base or modified
            OwnerWidget->AppendCharacter(bShift ? SymbolPair->Value : SymbolPair->Key);
            return true;
        }


        TCHAR TypedChar = InKeyEvent.GetCharacter();

        // Check if char is in ASCII printable range
        if (TypedChar >= 32 && TypedChar != 127 && FChar::IsPrint(TypedChar))
        {
            // Convert uppercase letters to lowercase if Shift or CapsLock is not active 
            bool isUppercase = InKeyEvent.IsShiftDown() != InKeyEvent.AreCapsLocked();
            if (FChar::IsAlpha(TypedChar) && !isUppercase)
            {
                TypedChar = FChar::ToLower(TypedChar);
            }

            OwnerWidget->AppendCharacter(TypedChar);
            return true;
        }

        return false;
    }

private:
	TWeakObjectPtr<UChatBox> OwnerWidget;
};