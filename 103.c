#include <stdio.h>

int main()
{
    int n, i, j;
    int leftSum, rightSum;
    int pivot = -1;

    scanf("%d", &n);

    int nums[n];

    for(i = 0; i < n; i++)
    {
        scanf("%d", &nums[i]);
    }

    for(i = 0; i < n; i++)
    {
        leftSum = 0;
        rightSum = 0;

        for(j = 0; j < i; j++)
        {
            leftSum = leftSum + nums[j];
        }

        for(j = i + 1; j < n; j++)
        {
            rightSum = rightSum + nums[j];
        }

        if(leftSum == rightSum)
        {
            pivot = i;
            break;
        }
    }

    printf("%d", pivot);

    return 0;
}