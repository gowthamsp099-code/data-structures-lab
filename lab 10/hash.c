#include <stdio.h>
#define MAX 100

int ht[MAX];
int m;

void insert(int key)
{
    int addr, i, count = 0;
    addr = key % m;
    i = addr;
    while (ht[i] != -1)
    {
        printf("Collision for key %d at address %02d\n", key, i);
        i = (i + 1) % m;
        count++;
        if (count == m)
        {
            printf("Hash table is full. Key %d cannot be inserted\n", key);
            return;
        }
    }
    ht[i] = key;
    printf("Key %d stored at address %02d\n", key, i);
}

void display()
{
    int i;
    printf("\nHash Table\n");
    printf("Address\tKey\n");
    for (i = 0; i < m; i++)
    {
        if (ht[i] == -1)
            printf("%02d\t----\n", i);
        else
            printf("%02d\t%d\n", i, ht[i]);
    }
}

int main()
{
    int n, i, key;
    printf("Enter the size of hash table (m): ");
    scanf("%d", &m);
    for (i = 0; i < m; i++)
        ht[i] = -1;

    printf("Enter the number of employee records (N): ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("Enter 4-digit key of employee %d: ", i + 1);
        scanf("%d", &key);
        insert(key);
    }
    display();
    return 0;
}
