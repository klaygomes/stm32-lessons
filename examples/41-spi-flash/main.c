#include <stdio.h>
#include <string.h>

#include "key.h"
#include "led.h"
#include "storage.h"
#include "usart.h"

// start snippet place
#define DIARY       0xFFF000
#define NEVER_USED  0xFF
// end snippet place

// start snippet show
static int show_diary(void)
{
    char letter;
    int length = 0;

    while (length < SECTOR_SIZE) {
        Storage_Read(DIARY + length, &letter, 1);
        if (letter == NEVER_USED) {
            break;
        }
        printf("%c", letter);
        length++;
    }
    return length;
}
// end snippet show

// start snippet main
int main(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    LED_Init();
    KEY_Init();
    USART1_Init(115200);
    Storage_Init();

    printf("The memory's name is %06lX. Dear diary...\r\n", Storage_Name());
    int length = show_diary();

    while (1) {
        if (line_is_ready) {
            int size = strlen(line);
            if (length + size + 2 <= SECTOR_SIZE) {
                Storage_Write(DIARY + length, line, size);
                Storage_Write(DIARY + length + size, "\r\n", 2);
                length += size + 2;
                LED0 = !LED0;
            } else {
                printf("The page is full.\r\n");
            }
            line_is_ready = 0;
        }
        if (KEY_Scan(0) == KEY_UP_PRESSED) {
            Storage_Erase(DIARY);
            length = 0;
            printf("A new page.\r\n");
        }
    }
}
// end snippet main
