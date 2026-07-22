#include "UI.h"
#include <stdio.h>

int main(void)
{
    PCUI ui;

    if (!UI_Init(&ui))
    {
        printf("Failed to initialize UI.\n");
        return 1;
    }

    // Main UI loop.
    while (!UI_ShouldClose(&ui))
    {   
		UI_Update(&ui);
        UI_Draw(&ui);
    }

    UI_Close(&ui);

    return 0;
}