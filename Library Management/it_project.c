#include <stdio.h>
#include <string.h>

void add_book(char *newbook)
{
    printf("book added successfully\n");
}

void delete_book(const char *delword)
{
    FILE *ptr1 = fopen("library.txt", "r");
    if (ptr1 == NULL)
    {
        printf("Error opening file.\n");
        return;
    }
    FILE *ptr2 = fopen("librarytemp.txt", "w");
    if (ptr2 == NULL)
    {
        printf("Error opening file.\n");
        fclose(ptr2);
        return;
    }
    char line[100];
    while (fgets(line, sizeof(line), ptr1))
    {
        if (strstr(line, delword))
        {
        }
        else
        {
            fputs(line, ptr2);
        }
    }

    fclose(ptr1);
    fclose(ptr2);

    remove("library.txt");
    rename("librarytemp.txt", "library.txt");
}

void search_book(const char *serword)
{
    FILE *ptr3 = fopen("library.txt", "r");
    if (ptr3 == NULL)
    {
        printf("Error opening file.\n");
        return;
    }
    char line[100];
    int a;
    while (fgets(line, sizeof(line), ptr3))
    {
        if (strstr(line, serword))
        {
            a = 1;
        }
        else
        {
        }
    }
    if (a == 1)
    {
        printf("your searched book is available in our library\n");
    }
    else
    {
        printf("your searched book is not available in our library\n");
    }
    fclose(ptr3);
}

void history(const char *history)
{
    FILE *ptr5 = fopen("history.txt", "a");
    if (ptr5 == NULL)
    {
        printf("Error opening file.\n");
        return;
    }
    fprintf(ptr5, "%s\n", history);
    fclose(ptr5);
}

int main()
{
    FILE * file = fopen("history.txt","r");
    if (file == NULL)
        {
            FILE * file2=fopen("history.txt","w");
            fclose(file2);
        }
        fclose(file);
        FILE * file3 = fopen("library.txt","r");
    if (file3 == NULL)
        {
            FILE * file4=fopen("library.txt","w");
            fclose(file4);
        }
        fclose(file3);
    int input;
    char aaa[100] = "code started from new";
    history(aaa);
    int b = 0;
start:
    printf("enter:\n0 for exit\n1 for add a book in library system.\n2 for delete a book from library system.\n3 for search for a book.\n4 for seeing history\n");
    scanf("%d", &input);
    if (b > 0)
    {
        char aa[100] = "code started again";
        history(aa);
    }
    b++;
    FILE *ptr = NULL;
    switch (input)
    {
    case 0:
    {
        FILE *ptr8 = fopen("history.txt", "a");
        if (ptr8 == NULL)
        {
            printf("Error opening file.\n");
            return 1;
        }
        char aa[100] = "code exited";
        fprintf(ptr8, "%s\n", aa);
        fclose(ptr8);
        goto end;
    }
    case 1:
    {
        char newbook[100];
        int len;
        ptr = fopen("library.txt", "a");
        if (ptr == NULL)
        {
            printf("Error opening file.\n");
            fclose(ptr);
            return 1;
        }
        printf("enter a book name which you want to add\n");
        while (getchar() != '\n')
            ;
        scanf("%[^\n]", newbook);
        char aa[100];
        snprintf(aa, sizeof(aa), "book %s added to library", newbook);
        history(aa);
        len = strlen(newbook);
        puts(newbook);
        // gets(newbook);
        fprintf(ptr, "%s\n", newbook);
        add_book(newbook);
        fclose(ptr);
        goto start;
        break;
    }

    case 2:
    {
        char delword[100];
        printf("enter the book name which you want to delete:\n");
        while (getchar() != '\n')
            ;
        scanf("%[^\n]", delword);
        char aa[100];
        snprintf(aa, sizeof(aa), "book %s removed from library", delword);
        history(aa);
        delete_book(delword);
        printf("book removed from library suucssesfully\n");
        goto start;
        break;
    }

    case 3:
    {
        char serword[100];
        printf("enter the book name which you want to search:\n");
        while (getchar() != '\n')
            ;
        scanf("%[^\n]", serword);
        char aa[100];
        snprintf(aa, sizeof(aa), "book %s searched from library", serword);
        history(aa);
        search_book(serword);
        goto start;
        break;
    }

    case 4:
    {
        char historyy[500];
        char aa[100] = "history cheked";
        FILE *ptr7 = fopen("history.txt", "a");
        if (ptr7 == NULL)
        {
            printf("Error opening file.\n");
            return 1;
        }
        fprintf(ptr7, "%s\n", aa);
        fclose(ptr7);
        FILE *ptr4 = fopen("history.txt", "r");
        if (ptr4 == NULL)
        {
            printf("Error opening file.\n");
            return 1;
        }
        while (fgets(historyy, sizeof(historyy), ptr4))
        {
            printf("%s\n", historyy);
        }
        fclose(ptr4);
        goto start;
        break;
    }

    default:
    {
        printf("plz enter valid num\ntry again:\n");
        FILE *ptr6 = fopen("history.txt", "a");
        if (ptr6 == NULL)
        {
            printf("Error opening file.\n");
            return 1;
        }
        char aa[100] = "entered wrong num tried again";
        fprintf(ptr6, "%s\n", aa);
        fclose(ptr6);
        goto start;
        break;
    }
    }
end:
    return 0;
}