
#include <stdio.h>
#include <stdlib.h>

struct Student
{
    int roll, marks;
    char name[20];
};

struct Node
{
    struct Student s;
    struct Node *left, *right;
};

struct Student a[20];
int n = 0;

// BST Insert
struct Node* insert(struct Node *root, struct Student x)
{
    if(root == NULL)
    {
        root = malloc(sizeof(struct Node));
        root->s = x;
        root->left = NULL;
        root->right = NULL;
        return root;
    }

    if(x.roll < root->s.roll)
        root->left = insert(root->left, x);
    else
        root->right = insert(root->right, x);

    return root;
}

// BST Search
void search(struct Node *root, int r)
{
    if(root == NULL)
        printf("Not Found");

    else if(root->s.roll == r)
        printf("Name: %s\nMarks: %d",
               root->s.name, root->s.marks);

    else if(r < root->s.roll)
        search(root->left, r);

    else
        search(root->right, r);
}

// Binary Search
void binary(int r)
{
    int low = 0, high = n-1, mid;

    while(low <= high)
    {
        mid = (low + high) / 2;

        if(a[mid].roll == r)
        {
            printf("Name: %s\nMarks: %d",
                   a[mid].name, a[mid].marks);
            return;
        }

        else if(r < a[mid].roll)
            high = mid-1;

        else
            low = mid+1;
    }

    printf("Not Found");
}

int main()
{
    struct Node *root = NULL;
    int ch, r, i, same;

    while(1)
    {
        printf("\n\n1. Add Student");
        printf("\n2. BST Search");
        printf("\n3. Binary Search");
        printf("\n4. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &ch);

        if(ch == 1)
        {
            if(n == 20)
            {
                printf("Record Full");
                continue;
            }

            printf("Enter Roll Number: ");
            scanf("%d", &a[n].roll);

            same = 0;

            for(i = 0; i < n; i++)
            {
                if(a[i].roll == a[n].roll)
                    same = 1;
            }

            if(same == 1)
            {
                printf("Roll Number Already Exists!");
                continue;
            }

            printf("Enter Name: ");
            scanf("%s", a[n].name);

            printf("Enter Marks: ");
            scanf("%d", &a[n].marks);

            root = insert(root, a[n]);
            n++;

            printf("Student Added!");
        }

        else if(ch == 2)
        {
            printf("Enter Roll Number: ");
            scanf("%d", &r);
            search(root, r);
        }

        else if(ch == 3)
        {
            printf("Enter Roll Number: ");
            scanf("%d", &r);
            binary(r);
        }

        else if(ch == 4)
            break;
    }

    return 0;
}
