
#include <stdio.h>

int main()
{
    int a;

    printf("Enter number of heaps: ");
    scanf("%d", &a);

    int arr[a];
    int sum = 0;
    int turn = 1;

    printf("Enter number of sticks in each heap:\n");

    for(int i = 0; i < a; i++)
    {
        printf("Heap number %d: ", i + 1);
        scanf("%d", &arr[i]);
    }

    printf("\nLets start the game!\n");

    int heap, sticks;

    while(1)
    {
        
        sum = 0;

        for(int i = 0; i < a; i++)
        {
            sum += arr[i];
        }
        
        if(sum == 1)
        {
            printf("\nPlayer %d loses the game!\n", turn);
            break;
        }

        printf("\nPlayer %d's turn:\n", turn);

        int flag = 0;

        while(flag != 1)
        {
            printf("Select the heap from 1-%d: ", a);
            scanf("%d", &heap);

            if(heap < 1 || heap > a)
            {
                printf("*** Invalid heap number ***\n");
            }
            else if(arr[heap - 1] == 0)
            {
                printf("*** Heap is empty! Select another heap ***\n");
            }
            else
            {
                flag = 1;
            }
        }

        flag = 0;

        while(flag != 1)
        {
            printf("Enter the number of sticks to remove "
                   "(Remaining sticks = %d): ", arr[heap - 1]);

            scanf("%d", &sticks);

            if(sticks <= 0 || sticks > arr[heap - 1])
            {
                printf("*** Invalid Input! Please retry ***\n");
            }
            else
            {
                arr[heap - 1] -= sticks;
                flag = 1;
            }
        }

        printf("\nRemaining heaps:\n");

        for(int i = 0; i < a; i++)
        {
            printf("Heap %d: %d sticks\n", i + 1, arr[i]);
        }

        turn = 3 - turn;
    }

    return 0;
}
