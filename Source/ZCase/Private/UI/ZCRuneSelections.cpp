// yourenyouyu


#include "UI/ZCRuneSelections.h"

void UZCRuneSelections::SelectedRuneType(ERunes RuneType)
{
	if (PlayerRef)
	{
		PlayerRef->ActiveRune = RuneType;
	}
}
