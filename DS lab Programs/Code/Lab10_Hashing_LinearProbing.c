/* Lab 10: Hashing with linear probing
   A file F of N employee records is identified by a set K of 4-digit keys.
   F is kept in memory in a hash table HT of m locations with 2-digit addresses L.
   Hash function H(K) = K mod m maps each key to an address.
   Collisions are resolved using linear probing. */
#include <stdio.h>
#define MAX 100

struct employee
{
    int key;        /* 4-digit employee key */
    char name[30];
};

struct employee HT[MAX];
int m;

int hash(int key)
{
    return key % m;
}

void insertRecord(struct employee emp)
{
    int addr = hash(emp.key), i;
    for (i = 0; i < m; i++)
    {
        int probe = (addr + i) % m;
        if (HT[probe].key == -1)
        {
            HT[probe] = emp;
            if (i == 0)
                printf("Key %d -> H(K) = %02d, stored at address %02d\n",
                       emp.key, addr, probe);
            else
                printf("Key %d -> H(K) = %02d, collision! stored at address %02d (linear probing)\n",
                       emp.key, addr, probe);
            return;
        }
        if (HT[probe].key == emp.key)
        {
            printf("Key %d already exists, record not inserted\n", emp.key);
            return;
        }
    }
    printf("Hash table is full! Key %d cannot be inserted\n", emp.key);
}

void searchRecord(int key)
{
    int addr = hash(key), i;
    for (i = 0; i < m; i++)
    {
        int probe = (addr + i) % m;
        if (HT[probe].key == -1)
            break;
        if (HT[probe].key == key)
        {
            printf("Record found at address %02d: Key = %d, Name = %s\n",
                   probe, HT[probe].key, HT[probe].name);
            return;
        }
    }
    printf("Record with key %d not found\n", key);
}

void displayTable()
{
    int i;
    printf("\nHash Table:\n");
    printf("Address   Key    Name\n");
    printf("---------------------------\n");
    for (i = 0; i < m; i++)
    {
        if (HT[i].key == -1)
            printf("  %02d      ----   ----\n", i);
        else
            printf("  %02d      %d   %s\n", i, HT[i].key, HT[i].name);
    }
}

int main()
{
    int n, i, key;
    struct employee emp;

    printf("Enter size of hash table (m): ");
    scanf("%d", &m);
    for (i = 0; i < m; i++)
        HT[i].key = -1;

    printf("Enter number of employee records (N): ");
    scanf("%d", &n);
    if (n > m)
    {
        printf("N cannot be greater than m\n");
        return 0;
    }
    for (i = 0; i < n; i++)
    {
        printf("Enter 4-digit key and name of employee %d: ", i + 1);
        scanf("%d %s", &emp.key, emp.name);
        if (emp.key < 1000 || emp.key > 9999)
        {
            printf("Key must be 4 digits, record skipped\n");
            continue;
        }
        insertRecord(emp);
    }

    displayTable();

    printf("\nEnter a key to search: ");
    scanf("%d", &key);
    searchRecord(key);
    return 0;
}
