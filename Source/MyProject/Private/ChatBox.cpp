// Fill out your copyright notice in the Description page of Project Settings.


#include "ChatBox.h"

const FString CORRECT_STRING = "This is the correct string :)";
const FColor HIGHLIGHT_RED = FColor(255, 0, 0);
const FColor HIGHLIGHT_GREEN = FColor(0, 255, 0);

class HighlightTag {
public:
    FColor color;
    unsigned int start;
    unsigned int end;
    HighlightTag(int start, int end, FColor color) {
        this->start = start;
        this->end = end;
        this->color = color;
    }
};

class Highlights {
public:
    vector<HighlightTag> tags;
};


FColor validate(TCHAR current, TCHAR correct) {
    if (current == correct) return HIGHLIGHT_GREEN;
    return HIGHLIGHT_RED;
}

Highlights validate(const FString current, const FString correct) {
    Highlights highlights;
    if (current.Len() == 0) return highlights;

    int start = 0;
    // find the color of the first tag
    FColor color = validate(current[0], correct[0]);
    // loop through each letter, creating new tags when the color changes.
    int minLength = min(current.Len(), correct.Len());
    for (int i = 1; i < minLength; i++) {
        FColor newColor = validate(current[i], correct[i]);
        if (color != newColor) {
            highlights.tags.push_back(HighlightTag(
                start, i - 1, color
            ));
            start = i;
            color = newColor;
        }
    }
    // Add the last tag which was not closed
    highlights.tags.push_back(HighlightTag(start, minLength - 1, color));

    if (current.Len() < correct.Len()) {
        highlights.tags.push_back(HighlightTag(minLength, current.Len() - 1, HIGHLIGHT_RED));
    }
    return highlights;
}

FString createRichTextString(const FString text, const Highlights highlights) {
    FString stylized = "";
    int currentTag = 0;
    bool tagBegan = false;
    for (int i = 0; i < text.Len(); i++) {
        if (!tagBegan && highlights.tags[currentTag].start == i) {
            tagBegan = true;
            if (highlights.tags[currentTag].color == HIGHLIGHT_GREEN) stylized += "<correct>";
            else stylized += "<incorrect>";
        }
        stylized += text[i];
        if (tagBegan && highlights.tags[currentTag].end == i) {
            tagBegan = false;
            stylized += "</>";
            currentTag++;
        }
    }
    return stylized;
}



void UChatBox::NativeConstruct()
{
	Super::NativeConstruct();

	if (FSlateApplication::IsInitialized() && !InputProcessor.IsValid())
	{
        // register the input processor so it can intercept all key events for typing
		InputProcessor = MakeShared<CharInputProcessorHelper>(this);
		FSlateApplication::Get().RegisterInputPreProcessor(InputProcessor);
	}

    // add all the symbol keys where we can't use ascii conversions, first tuple item is the base symbol, second is with modifier
    MAPPINGS.Add(EKeys::One, MakeTuple(TEXT('1'), TEXT('!')));
    MAPPINGS.Add(EKeys::Two, MakeTuple(TEXT('2'), TEXT('@')));
    MAPPINGS.Add(EKeys::Three, MakeTuple(TEXT('3'), TEXT('#')));
    MAPPINGS.Add(EKeys::Four, MakeTuple(TEXT('4'), TEXT('$')));
    MAPPINGS.Add(EKeys::Five, MakeTuple(TEXT('5'), TEXT('%')));
    MAPPINGS.Add(EKeys::Six, MakeTuple(TEXT('6'), TEXT('^')));
    MAPPINGS.Add(EKeys::Seven, MakeTuple(TEXT('7'), TEXT('&')));
    MAPPINGS.Add(EKeys::Eight, MakeTuple(TEXT('8'), TEXT('*')));
    MAPPINGS.Add(EKeys::Nine, MakeTuple(TEXT('9'), TEXT('(')));
    MAPPINGS.Add(EKeys::Zero, MakeTuple(TEXT('0'), TEXT(')')));
    MAPPINGS.Add(EKeys::Hyphen, MakeTuple(TEXT('-'), TEXT('_')));
    MAPPINGS.Add(EKeys::Equals, MakeTuple(TEXT('='), TEXT('+')));
    MAPPINGS.Add(EKeys::LeftBracket, MakeTuple(TEXT('['), TEXT('{')));
    MAPPINGS.Add(EKeys::RightBracket, MakeTuple(TEXT(']'), TEXT('}')));
    MAPPINGS.Add(EKeys::Backslash, MakeTuple(TEXT('\\'), TEXT('|')));
    MAPPINGS.Add(EKeys::Semicolon, MakeTuple(TEXT(';'), TEXT(':')));
    MAPPINGS.Add(EKeys::Apostrophe, MakeTuple(TEXT('\''), TEXT('"')));
    MAPPINGS.Add(EKeys::Comma, MakeTuple(TEXT(','), TEXT('<')));
    MAPPINGS.Add(EKeys::Period, MakeTuple(TEXT('.'), TEXT('>')));
    MAPPINGS.Add(EKeys::Slash, MakeTuple(TEXT('/'), TEXT('?')));
    MAPPINGS.Add(EKeys::Tilde, MakeTuple(TEXT('`'), TEXT('~')));
    MAPPINGS.Add(EKeys::SpaceBar, MakeTuple(TEXT(' '), TEXT(' ')));
}

void UChatBox::NativeDestruct()
{
	if (FSlateApplication::IsInitialized() && InputProcessor.IsValid())
	{
        // cleanup so the processor doesn't carry over editor runs
		FSlateApplication::Get().UnregisterInputPreProcessor(InputProcessor);
		InputProcessor.Reset();
	}

	Super::NativeDestruct();
}

// Converts a raw text string into a tagged one with correct and incorrect highlights
void UChatBox::UpdateRichText(const FText& NewText)
{
	if (RichTextBlockWidget)
	{
        Highlights highlights = validate(NewText.ToString(), CORRECT_STRING);

        FText text = FText::FromString(createRichTextString(NewText.ToString(), highlights));

		RichTextBlockWidget->SetText(text);
	}
}

void UChatBox::AppendCharacter(TCHAR InChar)
{
	CurrentRawText.AppendChar(InChar);
	UpdateRichText(FText::FromString(CurrentRawText));
}

void UChatBox::HandleBackspace()
{
	if (CurrentRawText.Len() > 0)
	{
		CurrentRawText.RemoveAt(CurrentRawText.Len() - 1);
		UpdateRichText(FText::FromString(CurrentRawText));
	}
}