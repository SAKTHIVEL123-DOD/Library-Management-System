#include <stdio.h>
#include <string.h>
#include <time.h>

enum Status{

    AVAILABLE,
    ISSUED
};

typedef struct{

    char name[50];
    char author[50];
    int id;
    float price;
    enum Status status;
}Book;

typedef struct{

    char name[50];
    char email[50];
    char phoneNumber[20];
    int id;
}Member;

typedef struct{

    int memberId;
    int bookId;
    time_t issueTime;
    time_t dueTime;
}Issue;

char *statusVals[] = {"AVAILABLE", "ISSUED"};

int bookOperations();

int addBook();
int displayBooks();
int searchBook();
int searchById();
int searchByName();
int searchByAuthor();
int searchByStatus();
int updateBook();
int deleteBook();

int memberOperations();

int addMember();
int displayMembers();
int searchMember();
int searchByMemberId();
int searchByMemberName();
int searchByMemberEmail();
int searchByMemberPhoneNo();
int updateMember();
int deleteMember();

int issueBook();
int returnBook();
int displayIssuedBooks();
int displayAvailableBooks();

int addIssue(int, int);
int searchIssuedBook();
int searchIssuedMember();
int removeIssue(int);

void displayStatistics();

int countBooks();
int countMembers();
int countAvailableBooks();
int countIssuedBooks();

int displayMemberIssuedBooks();
int countMemberIssuedBooks(int);

int main(){

    while(1){
        puts("Select the operation:");
        puts("1. Book");
        puts("2. Member");
        puts("3. Issue Book");
        puts("4. Return Book");
        puts("5. Display issued Books");
        puts("6. Display available Books");
        puts("7.Search issued Book");
        puts("8. Search Issued Member");
        puts("9. Display Statistics");
        puts("10. Display Member Issued Books");
        puts("11. Exit");

        printf("Enter the choice: ");
        int choice;
        if(scanf("%d", &choice) != 1){
            puts("Enter the valid input!");
            while(getchar() != '\n');
            continue;
        }
        
        if(1 <= choice && choice <= 11){

            switch(choice){

                case 1:

                    bookOperations();
                    break;

                case 2:

                    memberOperations();
                    break;

                case 3:

                    issueBook();
                    break;

                case 4:

                    returnBook();
                    break;

                case 5:

                    displayIssuedBooks();
                    break;

                case 6:

                    displayAvailableBooks();
                    break;

                case 7:

                    searchIssuedBook();
                    break;

                case 8:

                    searchIssuedMember();
                    break;

                case 9:

                    displayStatistics();
                    break;

                case 10:

                    displayMemberIssuedBooks();
                    break;

                case 11:

                    return 0;
            }
        }
        else{
            puts("Enter the valid range of input!");
            continue;
        }

    }

    return 0;
}

int bookOperations(){
    while(1){
        puts("Select the book operations:");
        puts("1. Add book");
        puts("2. Display books");
        puts("3. Search book");
        puts("4. Update Book");
        puts("5. Delete Book");
        puts("6. Exit the book operations");

        printf("Enter the choice: ");
        int choice;
        if(scanf("%d", &choice) != 1){
            puts("Enter the valid input!");
            while(getchar() != '\n');
            continue;
        }

        if(choice >= 1 && choice <= 6){
            switch(choice){

                case 1:

                    addBook();
                    break;

                case  2:

                    displayBooks();
                    break;

                case 3:

                    searchBook();
                    break;

                case 4:

                    updateBook();
                    break;

                case 5:

                    deleteBook();
                    break;

                case 6:

                    return 0;

                default:

                    puts("Enter the correct choice!");
                    
            }
        }

        else{
            puts("Enter the valid range of input!");
            continue;
        }
        
    }
}

int addBook(){

    FILE *fp = fopen("books.txt", "a+");
    if(fp == NULL){
        puts("Book file open failed!");
        return 1;
    }

    int n;
    printf("How many books do you add? ");
    scanf("%d", &n);

    if(n <= 0){
        puts("Enter the valid input of add book!");
        return 1;
    }

    Book b1[n];
    char line[50];

    int highestId = 100;
    int existingId;
    for(int i = 0; i < n; i++){
        printf("Enter the book %d details:\n", i + 1);
        getchar();
        printf("Name: ");
        fgets(b1[i].name, sizeof(b1[i].name), stdin);
        b1[i].name[strcspn(b1[i].name, "\n")] = '\0';
        printf("Author: ");
        fgets(b1[i].author, sizeof(b1[i].author), stdin);
        b1[i].author[strcspn(b1[i].author, "\n")] = '\0';
        printf("Price: ");
        scanf("%f", &b1[i].price);
        b1[i].status = AVAILABLE ;
    }

    rewind(fp);
    char name[50];
    char author[50];
    float price;
    while(fscanf(fp, "ID: %d\nName: %49[^\n]\nAuthor: %49[^\n]\nPrice: %f\nStatus: %s\n", &existingId, name, author, &price, line) == 5){
        if(existingId > highestId){
            highestId = existingId;
        }
    }

    for(int i = 0; i < n; i++){
        highestId++;
        b1[i].id = highestId;
        fprintf(fp, "ID: %d\nName: %s\nAuthor: %s\nPrice: %.2f\nStatus: %s\n", b1[i].id, b1[i].name, b1[i].author, b1[i].price, statusVals[b1[i].status]);   
    }

    fclose(fp);
    return 0;
}

int displayBooks(){

    FILE *fp = fopen("books.txt", "r");
    if(fp == NULL){
        puts("Books file open failed!");
        return 1;
    }

    Book b1;

    char line[100];

    while(fscanf(fp, "ID: %d\nName: %49[^\n]\nAuthor: %49[^\n]\nPrice: %f\nStatus: %s\n", &b1.id, b1.name, b1.author, &b1.price, line) == 5){
        if(strcmp(line, "AVAILABLE") == 0){
            b1.status = AVAILABLE;
        }
        else{
            b1.status = ISSUED;
        }

        puts("Books details:");
        printf("\nID: %d\nName: %s\nAuthor: %s\nPrice: %.2f\nStatus: %s\n", b1.id, b1.name, b1.author, b1.price, statusVals[b1.status]);
    }

    fclose(fp);
    return 0;
}

int searchBook(){

    while(1){
        puts("Select the search operations:");
        puts("1. ID");
        puts("2. Name");
        puts("3. Author");
        puts("4. Status");
        puts("5. Exit the search operations");

        printf("Enter the choice: ");
        int choice;
        if(scanf("%d",&choice) != 1){
            puts("Enter the valid input!");
            while(getchar() != '\n');
            continue;
        }

        if(choice >= 1 && choice <= 5){
            switch(choice){

                case 1:

                    searchById();
                    break;

                case 2:

                    searchByName();
                    break;

                case 3:

                    searchByAuthor();
                    break;

                case 4:

                    searchByStatus();
                    break;

                case 5:

                    return 0;

                default:

                    puts("Select the correct choice!");
                
            }
        }
        else{
            puts("Enter the valid range of input!");
            continue;
        }
    }
}

int searchById(){

    FILE *fp = fopen("books.txt", "r");
    if(fp == NULL){
        puts("Books file open failed!");
        return 1;
    }

    int searchId;
    printf("Enter the search ID: ");
    if(scanf("%d", &searchId) != 1){
        fclose(fp);
        puts("Enter the valid input!");
        return 1;
    }

    Book b1;

    int found = 0;
    char line[100];
    while(fscanf(fp, "ID: %d\nName: %49[^\n]\nAuthor: %49[^\n]\nPrice: %f\nStatus: %s\n", &b1.id, b1.name, b1.author, &b1.price, line) == 5){
        if(strcmp(line, "AVAILABLE") == 0){
            b1.status = AVAILABLE;
        }
        else{
            b1.status = ISSUED;
        }
        if(b1.id == searchId){
            found = 1;
            puts("The book details of search by ID:");
            printf("ID: %d\nName: %s\nAuthor: %s\nPrice: %.2f\nStatus: %s\n", b1.id, b1.name, b1.author, b1.price, statusVals[b1.status]);
        }
    }

    fclose(fp);

    if(found == 1){
        printf("ID %d Book found!", searchId);
    }
    else{
        printf("ID %d Book not found!", searchId);
    }

    return 0;
}

int searchByName(){

    FILE *fp = fopen("books.txt", "r");
    if(fp == NULL){
        puts("Books file open failed!");
        return 1;
    }

    getchar();
    char searchName[50];
    printf("Enter the search book name: ");
    if( fgets(searchName, sizeof(searchName), stdin) == NULL){
        fclose(fp);
        puts("Enter the input!");
        return 1;
    }
    searchName[strcspn(searchName, "\n")] = '\0';

    Book b1;

    char line[100];
    int found = 0;
    while(fscanf(fp, "ID: %d\nName: %49[^\n]\nAuthor: %49[^\n]\nPrice: %f\nStatus: %s\n", &b1.id, b1.name, b1.author, &b1.price, line) == 5){
        if(strcmp(line, "AVAILABLE") == 0){
            b1.status = AVAILABLE;
        }
        else{
            b1.status = ISSUED;
        }

        if(strstr(b1.name, searchName) != NULL){
            found = 1;
            printf("The book details of search by name:\n");
            printf("ID: %d\nName: %s\nAuthor: %s\nPrice: %.2f\nStatus: %s\n", b1.id, b1.name, b1.author, b1.price, statusVals[b1.status]);
        }
    }

    if(found == 1){
        printf("Name %s Book found!",searchName);
    }
    else{
        printf("Name %s Book not found!", searchName);
    }

    fclose(fp);
    return 0;
}

int searchByAuthor(){

    FILE *fp = fopen("books.txt", "r");
    if(fp == NULL){
        puts("Book file open failed!");
        return 1;
    }

    getchar();
    char searchAuthor[50];
    printf("Enter the search book author: ");
    if(fgets(searchAuthor, sizeof(searchAuthor), stdin) == NULL){
        puts("Enter the input!");
        fclose(fp);
        return 1;
    }
    searchAuthor[strcspn(searchAuthor, "\n")] = '\0';

    Book b1;
    char line[100];
    int found = 0;
    while(fscanf(fp, "ID: %d\nName: %49[^\n]\nAuthor: %49[^\n]\nPrice: %f\nStatus: %s\n", &b1.id, b1.name, b1.author, &b1.price, line) == 5){
        if(strcmp(line, "AVAILABLE") == 0){
            b1.status = AVAILABLE;
        }
        else{
            b1.status = ISSUED;
        }

        if(strstr(b1.author, searchAuthor) != NULL){
            found = 1;
            printf("ID: %d\nName: %s\nAuthor: %s\nPrice: %.2f\nStatus: %s\n", b1.id, b1.name, b1.author, b1.price, statusVals[b1.status]);
        }
    }

    fclose(fp);

    if(found == 1){
        printf("Author %s Book found!", searchAuthor);
    }
    else{
        printf("Author %s Book not found!", searchAuthor);
    }

    return 0;
}

int searchByStatus(){

    FILE *fp = fopen("books.txt", "r");
    if(fp == NULL){
        puts("Book file open failed!");
        return 1;
    }

    while(1){
        char line[100];
        int found = 0;

        puts("Select the status to search the books:");
        puts("1. AVAILABLE");
        puts("2. ISSUED");
        puts("3. Exit the search the status");

        int choice;
        printf("Enter the choice: ");
        if(scanf("%d", &choice) != 1){
            puts("Enter the valid input!");
            while(getchar() != '\n');
            continue;
        }

        Book b1;

        if(choice >= 1 && choice <= 3){
            switch(choice){
            
                case 1:

                    rewind(fp);
                    while(fscanf(fp, "ID: %d\nName: %49[^\n]\nAuthor: %49[^\n]\nPrice: %f\nStatus: %49[^\n]\n", &b1.id, b1.name, b1.author, &b1.price, line) == 5){
                        if(strcmp(line, "AVAILABLE") == 0){
                            found = 1;
                            b1.status = AVAILABLE;
                            printf("ID: %d\nName: %s\nAuthor: %s\nPrice: %.2f\nStatus: %s\n", b1.id, b1.name, b1.author, b1.price, statusVals[b1.status]);
                        }
                    }

                    if(found == 1){
                        puts("Book found!");
                    }
                    else{
                        puts("Book not found!");
                    }

                    break;

                case 2:

                    rewind(fp);
                    while(fscanf(fp, "ID: %d\nName: %49[^\n]\nAuthor: %49[^\n]\nPrice: %f\nStatus: %49[^\n]\n", &b1.id, b1.name, b1.author, &b1.price, line) == 5){
                        if(strcmp(line, "ISSUED") == 0){
                            found = 1;
                            b1.status = ISSUED;
                            printf("ID: %d\nName: %s\nAuthor: %s\nPrice: %.2f\nStatus: %s\n", b1.id, b1.name, b1.author, b1.price, statusVals[b1.status]);
                        }
                    }

                    if(found == 1){
                        puts("Book found!");
                    }
                    else{
                        puts("Book not found!");
                    }

                    break;

                case 3:

                    fclose(fp);
                    return 0;

                default:
                    
                    puts("Select the correct choice!");
            }
        }
        else{
            puts("Enter the valid range of input!");
            continue;
        }
        
    }
}

int updateBook(){

    FILE *fp = fopen("books.txt", "r");
    if(fp == NULL){
        puts("Book file open failed!");
        return 1;
    }

    FILE *tfp = fopen("temp.txt", "w");
    if(tfp == NULL){
        puts("Temp file open failed!");
        fclose(fp);
        return 1;
    }

    int searchId;
    printf("Enter the book ID: ");
    if(scanf("%d", &searchId) != 1){
        puts("Invalid input!");
        while(getchar() != '\n');
        fclose(fp);
        fclose(tfp);
        return 1;
    }

    Book b1;
    char line[50];
    int found = 0;

    while(fscanf(fp, "ID: %d\nName: %49[^\n]\nAuthor: %49[^\n]\nPrice: %f\nStatus: %s\n", &b1.id, b1.name, b1.author, &b1.price, line) == 5){
        if(strcmp(line, "AVAILABLE") == 0){
            b1.status = AVAILABLE;
        }
        else{
            b1.status = ISSUED;
        }

        if(searchId == b1.id){
            printf("ID %d Book found!\n", searchId);
            found = 1;
            printf("ID: %d\nName: %s\nAuthor: %s\nPrice: %.2f\nStatus: %s\n", b1.id, b1.name, b1.author, b1.price, statusVals[b1.status]);
            
            int update = 1;
            while(update){
                puts("Select the what field do you update?");
                puts("1. Name");
                puts("2. Author");
                puts("3. Price");
                puts("4. Exit the update book operations");

                int choice;
                printf("Enter the choice to update? ");
                if(scanf("%d", &choice) != 1){
                    puts("Invalid input!");
                    while(getchar() != '\n');
                    continue;
                }
                getchar();
                
                if(choice >= 1 && choice <= 4){

                    switch(choice){

                        case 1:

                            printf("Enter the new name: ");
                            char name[50];
                            if(fgets(name, sizeof(name), stdin) == NULL){
                                puts("Enter the input!");
                                continue;
                            }

                            name[strcspn(name, "\n")] = '\0';

                            if(strlen(name) == 0){
                                puts("Book name cannot be empty!");
                                continue;
                            }
                            
                            strcpy(b1.name, name);

                            puts("Book name updated successfully!");
                            printf("ID: %d\nName: %s\nAuthor: %s\nPrice: %.2f\nStatus: %s\n", b1.id, b1.name, b1.author, b1.price, statusVals[b1.status]);

                            break;

                        case 2:

                            printf("Enter the new author name: ");
                            char author[50];
                            if(fgets(author, sizeof(author), stdin) == NULL){
                                puts("Enter the input!");
                                continue;
                            }
                            
                            author[strcspn(author, "\n")] = '\0';

                            if(strlen(author) == 0){
                                puts("Author name cannot be empty!");
                                continue;
                            }

                            strcpy(b1.author, author);

                            puts("Author name updated successfully!");
                            printf("ID: %d\nName: %s\nAuthor: %s\nPrice: %.2f\nStatus: %s\n", b1.id, b1.name, b1.author, b1.price, statusVals[b1.status]);

                            break;

                        case 3:

                            printf("Enter the new price: ");
                            if(scanf("%f", &b1.price) != 1){
                                puts("Invalid input!");
                                while(getchar() != '\n');
                                continue;
                            }

                            if(b1.price <= 0){
                                puts("Invalid price!");
                                continue;
                            }

                            puts("Price updated successfully!");
                            printf("ID: %d\nName: %s\nAuthor: %s\nPrice: %.2f\nStatus: %s\n", b1.id, b1.name, b1.author, b1.price, statusVals[b1.status]);

                            break;

                        case 4:

                            update = 0;
                            break;

                        default:

                            puts("Select the correct choice of the update the book!");

                    }
                }
                else{
                    puts("Enter the input to valid range!");
                    continue;
                }
            }
        }
        fprintf(tfp, "ID: %d\nName: %s\nAuthor: %s\nPrice: %.2f\nStatus: %s\n", b1.id, b1.name, b1.author, b1.price, statusVals[b1.status]);
    }

    fclose(fp);
    fclose(tfp);

    if(found == 1){
        if(rename("books.txt", "backup.txt") == 0){
            if(rename("temp.txt", "books.txt") != 0){
                if(rename("backup.txt", "books.txt") != 0){
                    puts("File rename failed!");
                    return 1;
                }
                else{
                    puts("Book update failed! original file restored successfully!");
                }
            }
            else{
                remove("backup.txt");
                puts("Book update successfully!");
            }
        }
        else{
            puts("Book backup failed!");
            return 1;
        }
        
    }
    else{
        printf("ID %d Book not found!", searchId);
        if(remove("temp.txt") != 0){
            puts("File temp remove failed!");
            return 1;
        }
    }

    return 0;
}

int deleteBook(){

    FILE *fp1 = fopen("books.txt", "r");
    if(fp1 == NULL){
        puts("Book file open failed!");
        return 1;
    }

    FILE *fp2 = fopen("temp.txt", "w");
    if(fp2 == NULL){
        puts("Temp file open failed!");
        fclose(fp1);
        return 1;
    }

    int deleteId;
    printf("Enter the ID to delete? ");
    if(scanf("%d", &deleteId) != 1){
        while(getchar() != '\n');
        fclose(fp1);
        fclose(fp2);
        return 1;
    }

    Book b1;

    char line[50];
    int found = 0;
    while(fscanf(fp1, "ID: %d\nName: %49[^\n]\nAuthor: %49[^\n]\nPrice: %f\nStatus: %s\n", &b1.id, b1.name, b1.author, &b1.price, line) == 5){
        if(strcmp(line, "AVAILABLE") == 0){
            b1.status = AVAILABLE;
        }
        else{
            b1.status = ISSUED;
        }

        if(b1.id == deleteId){
            found = 1;
            if(b1.status == ISSUED){
                puts("The book is issued. so, can't be deleted!");
                fclose(fp1);
                fclose(fp2);

                if(remove("temp.txt") != 0){
                    puts("File temp remove failed!");
                }      
                return 1;            
            }
        }
        else{
            fprintf(fp2, "ID: %d\nName: %s\nAuthor: %s\nPrice: %.2f\nStatus: %s\n", b1.id, b1.name, b1.author, b1.price, statusVals[b1.status]);
        }
    }

    fclose(fp1);
    fclose(fp2);

    if(found == 1){ 
        if(rename("books.txt", "backup.txt") == 0){
            if(rename("temp.txt", "books.txt") != 0){
                if(rename("backup.txt", "books.txt") != 0){
                    puts("File rename failed!");
                    return 1;
                }   
                else{
                    puts("Book delete failed! file restored successfully!");
                }
            }
            else{
                remove("backup.txt");
                puts("Book deleted successfully!");
            }
        }
        else{
            puts("Book backup failed!");
            return 1;
        }
    }
    else{
        puts("Book not found!");
        if(remove("temp.txt") != 0){
            puts("File temp remove failed!");
            return 1;
        }   
    }

    return 0;
}

int memberOperations(){

    while(1){
        puts("Select the member Operations:");
        puts("1. Add member");
        puts("2. Display members");
        puts("3. Search member");
        puts("4. Update member");
        puts("5. Delete member");
        puts("6. Exit member operations");

        int choice;
        printf("Enter the choice: ");
        if(scanf("%d", &choice) != 1){
            puts("Enter the valid input!");
            while(getchar() != '\n');
            continue;
        }

        if(choice >= 1 && choice <= 6){
            switch(choice){

                case 1:

                    addMember();
                    break;
                    
                case 2:

                    displayMembers();
                    break;

                case 3:

                    searchMember();
                    break;

                case 4:

                    updateMember();
                    break;

                case 5:

                    deleteMember();
                    break;

                case 6:

                    return 0;

                default:

                    puts("Enter the correct choice!");

            }
        }
        else{
            puts("Enter the valid range of input!");
            continue;
        }

    }
}

int addMember(){

    FILE *fp = fopen("members.txt", "a+");
    if(fp == NULL){
        puts("Member file open failed!");
        return 1;
    }

    int n;
    printf("How many members do you add? ");
    scanf("%d", &n);
    if(n <= 0){
        puts("Enter the valid input!");
        fclose(fp);
        return 1;
    }

    Member m1[n];
    getchar();
    for(int i = 0; i < n; i++){
        printf("Enter the meber %d details:\n", i + 1);
        printf("Name: ");
        fgets(m1[i].name, sizeof(m1[i].name), stdin);
        m1[i].name[strcspn(m1[i].name, "\n")] = '\0';
        printf("Email: ");
        fgets(m1[i].email, sizeof(m1[i].email), stdin);
        m1[i].email[strcspn(m1[i].email, "\n")] = '\0';
        printf("Phone No: ");
        fgets(m1[i].phoneNumber, sizeof(m1[i].phoneNumber), stdin);
        m1[i].phoneNumber[strcspn(m1[i].phoneNumber, "\n")] = '\0';
    }

    int highestId = 2000;
    int existingId;
    char name[50];
    char email[50];
    char phoneNumber[20];
    while(fscanf(fp, "ID: %d\nName: %49[^\n]\nEmail: %49[^\n]\nPhone No: %19[^\n]\n", &existingId, name, email, phoneNumber) == 4){
        if(existingId > highestId){
            highestId = existingId;
        }
    }

    for(int i = 0; i < n; i++){
        highestId++;
        m1[i].id = highestId;
        fprintf(fp, "ID: %d\nName: %s\nEmail: %s\nPhone No: %s\n", m1[i].id, m1[i].name, m1[i].email, m1[i].phoneNumber);
    }

    fclose(fp);
    return 0;
}

int displayMembers(){

    FILE *fp = fopen("members.txt", "r");
    if(fp == NULL){
        puts("Members file open failed!");
        return 1;
    }

    Member m1;

    while(fscanf(fp, "ID: %d\nName: %49[^\n]\nEmail: %49[^\n]\nPhone No: %19[^\n]\n", &m1.id, m1.name, m1.email, m1.phoneNumber) == 4){
        printf("ID: %d\nName: %s\nEmail: %s\nPhone No: %s\n", m1.id, m1.name, m1.email, m1.phoneNumber);
    }

    fclose(fp);
    return 0;
}

int searchMember(){
    while(1){
        puts("Select the search operations:");
        puts("1. ID");
        puts("2. Name");
        puts("3. Email");
        puts("4. Phone Number");
        puts("5. Exit the search operations");

        printf("Enter the choice: ");
        int choice;
        if(scanf("%d",&choice) != 1){
            puts("Enter the valid input!");
            while(getchar() != '\n');
            continue;
        }

        if(choice >= 1 && choice <= 5){
            switch(choice){

                case 1:

                    searchByMemberId();
                    break;

                case 2:

                    searchByMemberName();
                    break;

                case 3:

                    searchByMemberEmail();
                    break;

                case 4:

                    searchByMemberPhoneNo();
                    break;

                case 5:

                    return 0;

                default:

                    puts("Select the correct choice!");
                
            }
        }
        else{
            puts("Enter the valid range of input!");
            continue;
        }
    }
}

int searchByMemberId(){
    FILE *fp = fopen("members.txt", "r");
    if(fp == NULL){
        puts("Member file open failed!");
        return 1;
    }

    int searchId;
    printf("Enter the member id: ");
    if(scanf("%d", &searchId) != 1){
        puts("Enter the valid input!");
        fclose(fp);
        return 1;
    }

    Member m1;

    int found = 0;
    while(fscanf(fp, "ID: %d\nName: %49[^\n]\nEmail: %49[^\n]\nPhone No: %19[^\n]\n", &m1.id, m1.name, m1.email, m1.phoneNumber) == 4){
        if(searchId == m1.id){
            found = 1;
            printf("ID: %d\nName: %s\nEmail: %s\nPhone No: %s\n", m1.id, m1.name, m1.email, m1.phoneNumber);
        }
    }

    fclose(fp);

    if(found == 1){
        puts("Member ID found!");
    }
    else{
        puts("Member ID not found!");
    }

    return 0;
}

int searchByMemberName(){

    FILE *fp = fopen("members.txt", "r");
    if(fp == NULL){
        puts("Members file open failed!");
        return 1;
    }

    Member m1;

    getchar();
    char searchName[50];
    printf("Enter the member name: ");
    if(fgets(searchName, sizeof(searchName), stdin) == NULL){
        fclose(fp);
        puts("Enter the input!");
        return 1;
    }
    searchName[strcspn(searchName, "\n")] = '\0';

    int found = 0;
    while(fscanf(fp, "ID: %d\nName: %49[^\n]\nEmail: %49[^\n]\nPhone No: %19[^\n]\n", &m1.id, m1.name, m1.email, m1.phoneNumber) == 4){
        if(strcmp(searchName, m1.name) == 0){
            found = 1;
            printf("ID: %d\nName: %s\nEmail: %s\nPhone No: %s\n", m1.id, m1.name, m1.email, m1.phoneNumber);
        }
    }

    fclose(fp);

    if(found == 1){
        puts("Member found!");
    }
    else{
        puts("Member not found!");
    }

    return 0;
}

int searchByMemberEmail(){

    FILE *fp = fopen("members.txt", "r");
    if(fp == NULL){
        puts("Member file open failed!");
        return 1;
    }

    getchar();
    char email[50];
    printf("Enter the member email: ");
    if(fgets(email, sizeof(email), stdin) == NULL){
        puts("Enter the input!");
        fclose(fp);
        return 1;
    }
    email[strcspn(email, "\n")] = '\0';

    Member m1;

    int found = 0;
    while(fscanf(fp, "ID: %d\nName: %49[^\n]\nEmail: %49[^\n]\nPhone No: %19[^\n]\n", &m1.id, m1.name, m1.email, m1.phoneNumber) == 4){
        if(strcmp(email, m1.email) == 0){
            found = 1;
            printf("ID: %d\nName: %s\nEmail: %s\nPhone No: %s\n", m1.id, m1.name, m1.email, m1.phoneNumber);
        }
    }

    fclose(fp);

    if(found == 1){
        puts("Member found!");
    }
    else{
        puts("Member not found!");
    }

    return 0;
}

int searchByMemberPhoneNo(){

    FILE *fp = fopen("members.txt", "r");
    if(fp == NULL){
        puts("Member file open failed!");
        return 1;
    }
    getchar();

    char phoneNumber[20];
    printf("Enter the phone number: ");
    if(fgets(phoneNumber, sizeof(phoneNumber), stdin) == NULL){
        puts("Enter the input!");
        fclose(fp);
        return 1;
    }
    phoneNumber[strcspn(phoneNumber, "\n")] = '\0';

    Member m1;
    int found = 0;
    while(fscanf(fp, "ID: %d\nName: %49[^\n]\nEmail: %49[^\n]\nPhone No: %19[^\n]\n", &m1.id, m1.name, m1.email, m1.phoneNumber) == 4){
        if(strcmp(phoneNumber, m1.phoneNumber) == 0){
            found = 1;
            printf("ID: %d\nName: %s\nEmail: %s\nPhone No: %s\n", m1.id, m1.name, m1.email, m1.phoneNumber);
        }
    }

    fclose(fp);

    if(found == 1){
        puts("Member found!");
    }
    else{
        puts("Member not found!");
    }

    return 0;
}

int updateMember(){

    FILE *fp = fopen("members.txt", "r");
    if(fp == NULL){
        puts("Member file open failed!");
        return 1;
    }

    FILE *tfp = fopen("temp.txt","w");
    if(tfp == NULL){
        puts("Temp file open failed!");
        fclose(fp);
        return 1;
    }

    Member m1;

    int searchId;
    printf("Enter the ID to search? ");
    if(scanf("%d", &searchId) != 1){
        puts("Enter the valid input!");
        fclose(fp);
        fclose(tfp);
        return 1;
    }


    getchar();
    int found = 0;
    while(fscanf(fp, "ID: %d\nName: %49[^\n]\nEmail: %49[^\n]\nPhone No: %19[^\n]\n", &m1.id, m1.name, m1.email, m1.phoneNumber) == 4){
        if(searchId == m1.id){
            printf("ID %d Member found!\n",searchId);
            found = 1;
            printf("ID: %d\nName: %s\nEmail: %s\nPhone No: %s\n", m1.id, m1.name, m1.email, m1.phoneNumber);
            int update = 1;
            while(update){
                puts("Select the what field do you epdate?");
                puts("1. Name");
                puts("2. Email");
                puts("3. Phone Number");
                puts("4. Exit the update member operations");

                int choice;
                printf("Enter the choice to update? ");
                if(scanf("%d", &choice) != 1){
                    puts("Enter the valid input!");
                    while(getchar() != '\n');
                    continue;
                }
                getchar();

                if(choice >= 1 && choice <= 4){
                    switch(choice){

                        case 1:

                            printf("Enter the new name: ");
                            char name[50];
                            if(fgets(name, sizeof(name), stdin) == NULL){
                                puts("Enter the input!");
                                continue;
                            }
                            name[strcspn(name, "\n")] = '\0';

                            if(strlen(name) == 0){
                                puts("Enter the input");
                                continue;
                            }
                            
                            strcpy(m1.name, name);

                            puts("Member name updated successfully!");
                            printf("ID: %d\nName: %s\nEmail: %s\nPhone No: %s\n", m1.id, m1.name, m1.email, m1.phoneNumber);

                            break;

                        case 2:

                            printf("Enter the new email: ");
                            char email[50];
                            if(fgets(email, sizeof(email), stdin) == NULL){
                                puts("Enter the input!");
                                continue;
                            }
                            email[strcspn(email, "\n")] = '\0';
                            if(strlen(email) == 0){
                                puts("Enter the input");
                                continue;
                            }
                            strcpy(m1.email, email);

                            puts("Email updated successfully!");
                            printf("ID: %d\nName: %s\nEmail: %s\nPhone No: %s\n", m1.id, m1.name, m1.email, m1.phoneNumber);

                            break;

                        case 3:

                            printf("Enter the new Phone No: ");
                            char phoneNumber[20];
                            if(fgets(phoneNumber, sizeof(phoneNumber), stdin) == NULL){
                                puts("Enter the input!");
                                continue;
                            }
                            phoneNumber[strcspn(phoneNumber, "\n")] = '\0';
                            if(strlen(phoneNumber) == 0){
                                puts("Enter the input!");
                                continue;
                            }

                            strcpy(m1.phoneNumber, phoneNumber);

                            puts("Phone Number updated successfully!");
                            printf("ID: %d\nName: %s\nEmail: %s\nPhone No: %s\n", m1.id, m1.name, m1.email, m1.phoneNumber);

                            break;

                        case 4:

                            update = 0;
                            break;

                        default:

                            puts("Select the correct choice!");

                    }
                }
                else{
                    puts("Enter the valid range of the input!");
                    continue;
                }
            }
        }
        fprintf(tfp, "ID: %d\nName: %s\nEmail: %s\nPhone No: %s\n", m1.id, m1.name, m1.email, m1.phoneNumber);
    }

    fclose(fp);
    fclose(tfp);

    if(found == 1){
        if(rename("members.txt", "backup.txt") == 0){
            if(rename("temp.txt", "members.txt") != 0){
                if(rename("backup.txt", "members.txt") != 0){
                    puts("File rename failed!");
                    return 1;
                }
            }
            else{
                remove("backup.txt");
            }
        }
        else{
            puts("Member backup failed!");
            return 1;
        }
    }
    else{
        printf("ID %d Member not found!", searchId);
        if(remove("temp.txt") != 0){
            puts("Temp file remove failed!");
            return 1;
        }
    }

    return 0;
}

int deleteMember(){
    FILE *fp1 = fopen("members.txt", "r");
    if(fp1 == NULL){
        puts("Member file open failed!");
        return 1;
    }

    FILE *fp2 = fopen("temp.txt", "w");
    if(fp2 == NULL){
        puts("Temp file open failed!");
        fclose(fp1);
        return 1;
    }

    int deleteId;
    printf("Enter the ID to delete? ");
    if(scanf("%d", &deleteId) != 1){
        puts("Enter the valid input!");
        while(getchar() != '\n');
        fclose(fp1);
        fclose(fp2);
        return 1;
    }

    Member m1;

    int found = 0;
    while(fscanf(fp1, "ID: %d\nName: %49[^\n]\nEmail: %49[^\n]\nPhone No: %19[^\n]\n", &m1.id, m1.name, m1.email, m1.phoneNumber) == 4){
        if(m1.id == deleteId){
            found = 1;
            
            FILE *fp3 = fopen("issue.txt", "r");
            
            if(fp3 != NULL){
                Issue i1;

                char issueDateTime[30];
                char dueDateTime[30];
                while(fscanf(fp3, "Book ID: %d\nMember ID: %d\nDate & Time: %29[^\n]\nDue Date & Time: %29[^\n]\n", &i1.bookId, &i1.memberId, issueDateTime, dueDateTime) == 4){
                    if(deleteId == i1.memberId){
                        fclose(fp1);
                        fclose(fp2);
                        fclose(fp3);

                        remove("temp.txt");

                        puts("The member has borrowed books, so, the member cannot be deleted!");
                        return 1;
                    }
                }

                fclose(fp3);
            }
        }
        else{
            fprintf(fp2, "ID: %d\nName: %s\nEmail: %s\nPhone No: %s\n", m1.id, m1.name, m1.email, m1.phoneNumber);
        }
    }

    fclose(fp1);
    fclose(fp2);

    if(found == 1){
        if(rename("members.txt", "backup.txt") == 0){
            if(rename("temp.txt", "members.txt") != 0){
                if(rename("backup.txt","members.txt") != 0){
                    puts("Serious file error!");
                    return 1;
                }
            }
            else{
                remove("backup.txt");
                puts("Member deleted successfully!");
            }
        }
        else{
            puts("Backup file creation failed!");
            return 1;
        }
        
    }
    else{
        puts("Member not found!");
        if(remove("temp.txt") != 0){
            puts("File temp remove failed!");
            return 1;
        }
    }

    return 0;
}

int issueBook(){

    int memberId;
    int bookId;

    printf("Enter the Member ID: ");
    scanf("%d", &memberId);

    printf("Enter the Book ID: ");
    scanf("%d", &bookId);

    FILE *fp = fopen("members.txt", "r");
    if(fp == NULL){
        puts("Member file open failed!");
        return 1;
    }

    FILE *bfp = fopen("books.txt", "r");
    if(bfp == NULL){
        puts("Book file open failed!");
        fclose(fp);
        return 1;
    }

    Member m1;
    Book b1;

    int memberFound = 0;
    while(fscanf(fp, "ID: %d\nName: %49[^\n]\nEmail: %49[^\n]\nPhone No: %19[^\n]\n", &m1.id, m1.name, m1.email, m1.phoneNumber) == 4){
        if(memberId == m1.id){
            memberFound = 1;
        }
    }
    if(memberFound == 1){
        puts("Member found!");
        if(countMemberIssuedBooks(memberId) < 3){
            char line[50];
            int bookFound = 0;
            int bookAvailable = 0;
            while(fscanf(bfp, "ID: %d\nName: %49[^\n]\nAuthor: %49[^\n]\nPrice: %f\nStatus: %s\n", &b1.id, b1.name, b1.author, &b1.price, line) == 5){
                if(strcmp(line, "AVAILABLE") == 0){
                    b1.status = AVAILABLE;
                }
                else{
                    b1.status = ISSUED;
                }

                if(bookId == b1.id){
                    bookFound = 1;
                    if(b1.status == AVAILABLE){
                        bookAvailable = 1;
                    }
                    else{
                        bookAvailable = 0;
                    }
                }
            }

            if(bookFound == 1){
                puts("Book found!");
                if(bookAvailable == 1){
                    puts("Book is available!");

                    FILE *tfp = fopen("temp.txt", "w");
                    if(tfp == NULL){
                        puts("File open failed!");
                        fclose(fp);
                        fclose(bfp);
                        return 1;
                    }

                    rewind(bfp);
                    while(fscanf(bfp, "ID: %d\nName: %49[^\n]\nAuthor: %49[^\n]\nPrice: %f\nStatus: %s\n", &b1.id, b1.name, b1.author, &b1.price, line) == 5){
                        if(strcmp(line, "AVAILABLE") == 0){
                            b1.status = AVAILABLE;
                        }
                        else{
                            b1.status = ISSUED;
                        }
                        if(bookId == b1.id){
                            b1.status = ISSUED;
                        }
                        fprintf(tfp, "ID: %d\nName: %s\nAuthor: %s\nPrice: %.2f\nStatus: %s\n", b1.id, b1.name, b1.author, b1.price, statusVals[b1.status]);
                    }          
                    
                    fclose(tfp);
                    fclose(fp);
                    fclose(bfp);

                    if(remove("books.txt") == 0){
                        if(rename("temp.txt", "books.txt") != 0){
                            puts("Book rename failed!");
                            return 1;
                        }
                        else{
                            if(addIssue(bookId, memberId) == 0){
                                puts("Book issued successfully!");
                            }
                            else{
                                FILE *temp1 = fopen("temp.txt", "w");
                                if(temp1 == NULL){
                                    puts("Temp file open failed!");
                                    return 1;
                                }

                                FILE *book = fopen("books.txt", "r");
                                if(book == NULL){
                                    puts("Book file open failed!");
                                    fclose(temp1);
                                    return 1;
                                }

                                Book b1;
                                
                                char line[50];
                                while(fscanf(book, "ID: %d\nName: %49[^\n]\nAuthor: %49[^\n]\nPrice: %f\nStatus: %49[^\n]\n", &b1.id, b1.name, b1.author, &b1.price, line) == 5){
                                    if(strcmp(line, "AVAILABLE") == 0){
                                        b1.status = AVAILABLE;
                                    }
                                    else{
                                        b1.status = ISSUED;
                                    }

                                    if(bookId == b1.id){
                                        b1.status = AVAILABLE;
                                    }

                                    fprintf(temp1, "ID: %d\nName: %s\nAuthor: %s\nPrice: %f\nStatus: %s\n", b1.id, b1.name, b1.author, b1.price, statusVals[b1.status]);
                                }

                                fclose(temp1);
                                fclose(book);

                                if(remove("books.txt") == 0){
                                    if(rename("temp.txt", "books.txt") != 0){ 
                                        puts("File rename failed!");
                                        puts("Book issue failed and rollback failed!");
                                        return 1;
                                    }
                                    else{
                                        puts("File rename successfully!");
                                        puts("Book issue failed, Book status restored!");
                                        return 1;
                                    }
                                }
                                else{
                                    puts("Book file remove failed!");
                                    return 1;
                                }
                            }
                        }
                    }
                    else{
                        puts("Book remove failed!");
                        return 1;
                    }
                }
                else{
                    puts("Book is already issued!");
                    fclose(fp);
                    fclose(bfp);
                }
            }

            else{
                puts("Book not found!");
                fclose(fp);
                fclose(bfp);
            }
        }
        else{
            fclose(fp);
            fclose(bfp);
            puts("Member has already issued 3 books!");
            return 1;
        }
    }

    else{
        puts("Memeber not found!");
        fclose(fp);
        fclose(bfp);
    }

    return 0;
}

int returnBook(){

    int bookId;
    printf("Enter the Book ID: ");
    scanf("%d", &bookId);

    FILE *fp = fopen("books.txt", "r");
    if(fp == NULL){
        puts("Book file open failed!");
        return 1;
    }

    Book b1;
    char line[50];
    int bookFound = 0;
    int bookStatus = 0;
    while(fscanf(fp, "ID: %d\nName: %49[^\n]\nAuthor: %49[^\n]\nPrice: %f\nStatus: %s\n", &b1.id, b1.name, b1.author, &b1.price, line) == 5){
        if(strcmp(line, "AVAILABLE") == 0){
            b1.status = AVAILABLE;
        }
        else{
            b1.status = ISSUED;
        }

        if(bookId == b1.id){
            bookFound = 1;
            bookStatus = b1.status;
        }
    }

    if(bookFound == 1){
        puts("Book found!");
        if(bookStatus == ISSUED){
            FILE *isp = fopen("issue.txt", "r");
            if(isp == NULL){
                puts("Issue file open failed!");
                fclose(fp);
                return 1;
            }

            Issue i1;
            char issueDateTime[30];
            char dueDateTime[30];
            int issueFound = 0;
            while(fscanf(isp, "Book ID: %d\nMember ID: %d\nDate & Time: %29[^\n]\nDue Date & Time: %29[^\n]\n", &i1.bookId, &i1.memberId, issueDateTime, dueDateTime) == 4){
                if(bookId == i1.bookId){
                    issueFound = 1;  

                    int day;
                    int mon;
                    int year;
                    int hour;
                    int min;
                    int sec;

                    sscanf(dueDateTime, "%d/%d/%d %d:%d:%d", &day, &mon, &year, &hour, &min, &sec);
                    
                    struct tm dueTime = {0};
                    dueTime.tm_mday = day;
                    dueTime.tm_mon = mon - 1;
                    dueTime.tm_year = year - 1900;
                    dueTime.tm_hour = hour;
                    dueTime.tm_min = min;
                    dueTime.tm_sec = sec;
                    dueTime.tm_isdst = -1;

                    time_t duetime = mktime(&dueTime);
                    time_t currenttime = time(NULL);

                    if(duetime < currenttime){
                        double result = difftime(currenttime, duetime);
                        int dueTimeResult = result / (24 * 60 * 60);

                        printf("Due days: %d\n", dueTimeResult);
                    }
                    else{
                        printf("No due!\n");
                    }
                }
            }

            if(issueFound == 1){
                puts("Book is issued!");

                FILE *tfp = fopen("temp.txt", "w");
                if(tfp == NULL){
                    puts("Temp file open failed!");
                    fclose(fp);
                    fclose(isp);
                    return 1;
                }

                rewind(fp);
                while(fscanf(fp, "ID: %d\nName: %49[^\n]\nAuthor: %49[^\n]\nPrice: %f\nStatus: %s\n", &b1.id, b1.name, b1.author, &b1.price, line) == 5){
                    if(strcmp(line, "AVAILABLE") == 0){
                        b1.status = AVAILABLE;
                    }
                    else{
                        b1.status = ISSUED;
                    }

                    if(bookId == b1.id){
                        b1.status = AVAILABLE;
                    }
                    fprintf(tfp, "ID: %d\nName: %s\nAuthor: %s\nPrice: %.2f\nStatus: %s\n", b1.id, b1.name, b1.author, b1.price, statusVals[b1.status]);
                }

                fclose(fp);
                fclose(tfp);
                fclose(isp);

                if(rename("books.txt", "books_backup.txt") == 0){
                    if(rename("temp.txt", "books.txt") != 0){
                        if(rename("books_backup.txt", "books.txt") != 0){
                            puts("File rename failed!");
                            return 1;
                        }
                        else{
                            puts("Book return failed! Original file restored successfully!");
                            return 1;
                        }
                    }
                    else{
                        
                        if(removeIssue(bookId) == 0){
                            remove("books_backup.txt");
                            puts("Book return update successfully!");
                        }
                        else{
                            if(remove("books.txt") == 0){
                                if(rename("books_backup.txt", "books.txt") != 0){
                                    puts("book return failed and rollback failed!");
                                    return 1;
                                }
                                else{
                                    puts("book return failed, book status restored!");
                                    return 1;
                                }
                            }
                            else{
                                puts("book remove failed!");
                                return 1;
                            }
                        }
                    }
                }
                else{
                    puts("Book backup failed!");
                }
            }
            else{
                puts("The book is not found in issue file!");
                fclose(isp);
                fclose(fp);
                return 1;
            }
        }
        else{
            puts("Book is already available!");
            fclose(fp);
        }
    }
    else{
        puts("Book not found!");
        fclose(fp);
    }

    return 0;
}

int displayIssuedBooks(){

    FILE *fp = fopen("books.txt", "r");
    if(fp == NULL){
        puts("Book file open failed!");
        return 1;
    }

    Book b1;

    char line[50];
    printf("Issued Books details:\n");
    int found = 0;
    while(fscanf(fp, "ID: %d\nName: %49[^\n]\nAuthor: %49[^\n]\nPrice: %f\nStatus: %s\n", &b1.id, b1.name, b1.author, &b1.price, line) == 5){
        if(strcmp(line, "ISSUED") == 0){
            b1.status = ISSUED;
        }
        else{
            b1.status = AVAILABLE;
        }

        if(b1.status == ISSUED){
            found = 1;
            printf("ID: %d\nName: %s\nAuthor: %s\nPrice: %.2f\nStatus: %s\n", b1.id, b1.name, b1.author, b1.price, statusVals[b1.status]);
        }
    }

    if(found == 0){
        puts("No books are currently issued!");
    }

    fclose(fp);
    return 0;
}

int displayAvailableBooks(){

    FILE *fp = fopen("books.txt", "r");
    if(fp == NULL){
        puts("Book file open failed!");
        return 1;
    }

    Book b1;

    char line[50];
    int found = 0;
    while(fscanf(fp, "ID: %d\nName: %49[^\n]\nAuthor: %49[^\n]\nPrice: %f\nStatus: %s\n", &b1.id, b1.name, b1.author, &b1.price, line) == 5){
        if(strcmp(line, "AVAILABLE") == 0){
            b1.status = AVAILABLE;
        }
        else{
            b1.status = ISSUED;
        }

        if(b1.status == AVAILABLE){
            found = 1;
            printf("ID: %d\nName: %s\nAuthor: %s\nPrice: %.2f\nStatus: %s\n", b1.id, b1.name, b1.author, b1.price, statusVals[b1.status]);
        }
    }

    if(found == 0){
        puts("No books are currently available!");
    }

    fclose(fp);
    return 0;
}

int addIssue(int bookId, int memberId){
    FILE *fp = fopen("issue.txt", "a");
    if(fp == NULL){
        puts("Issue file open failed!");
        return 1;
    }

    Issue i1;
    time(&i1.issueTime);

    i1.dueTime = i1.issueTime + (7 * 24 * 60 * 60);

    char timeStr[30];
    struct tm *local = localtime(&i1.issueTime);
    strftime(timeStr, sizeof(timeStr), "%d/%m/%Y %H:%M:%S", local);

    char dueTimeStr[30];
    struct tm *localdue = localtime(&i1.dueTime);
    strftime(dueTimeStr, sizeof(dueTimeStr), "%d/%m/%Y %H:%M:%S", localdue);

    i1.bookId = bookId;
    i1.memberId = memberId;

    int result = fprintf(fp, "Book ID: %d\nMember ID: %d\nDate & Time: %s\nDue Date & Time: %s\n", i1.bookId, i1.memberId, timeStr, dueTimeStr);

    if(result > 0){
        puts("File write successfully!");
    }
    else{
        puts("File write failure!");
        fclose(fp);
        return 1;
    }

    fclose(fp);
    return 0;
}

int searchIssuedBook(){

    int bookId;
    printf("Enter the Book ID: ");
    scanf("%d", &bookId);

    FILE *fp = fopen("issue.txt", "r");
    if(fp == NULL){
        puts("Issue file open failed!");
        return 1;
    }

    Issue i1;
    char issueDateTime[30];
    char dueDateTime[30];

    int memberId = 0;
    int found = 0;
    while(fscanf(fp, "Book ID: %d\nMember ID: %d\nDate & Time: %29[^\n]\nDue Date & Time: %29[^\n]\n", &i1.bookId, &i1.memberId, issueDateTime, dueDateTime) == 4){
        if(bookId == i1.bookId){
            found = 1;
            memberId = i1.memberId;
        }
    }

    fclose(fp);

    if(found == 1){
        printf("Member ID: %d\n", memberId);
        FILE *mfp = fopen("members.txt", "r");
        if(mfp == NULL){
            puts("Member file open failed!");
            return 1;
        }

        Member m1;
        int memberFound = 0;
        while(fscanf(mfp, "ID: %d\nName: %49[^\n]\nEmail: %49[^\n]\nPhone No: %19[^\n]\n", &m1.id, m1.name, m1.email, m1.phoneNumber) == 4){
            if(memberId == m1.id){
                memberFound = 1;
                printf("ID: %d\nName: %s\nEmail: %s\nPhone No: %s\n", m1.id, m1.name, m1.email, m1.phoneNumber);
            }
        }

        if(memberFound == 0){
            puts("Member record not found!");
        }

        fclose(mfp);
    }
    else{
        puts("Book is not currently issued!");
    }

    return 0;
}

int searchIssuedMember(){

    int memberId;
    printf("Enter the member ID: ");
    scanf("%d", &memberId);

    FILE *mfp = fopen("members.txt", "r");
    if(mfp == NULL){
        puts("Member file open failed!");
        return 1;
    }

    Member m1;
    int memberFound = 0;
    while(fscanf(mfp, "ID: %d\nName: %49[^\n]\nEmail: %49[^\n]\nPhone No: %19[^\n]\n", &m1.id, m1.name, m1.email, m1.phoneNumber) == 4){
        if(memberId == m1.id){
            memberFound = 1;
        }
    }

    fclose(mfp);

    if(memberFound == 0){
        puts("Member ID not found!");
        return 1;
    }

    FILE *fp = fopen("issue.txt", "r");
    if(fp == NULL){
        puts("Issue file open failed!");
        return 1;
    }

    Issue i1;
    char issueDateTime[30];
    char dueDateTime[30];
    int bookId = 0;
    int found = 0;
    while(fscanf(fp, "Book ID: %d\nMember ID: %d\nDate & Time: %29[^\n]\nDue Date & Time: %29[^\n]\n", &i1.bookId, &i1.memberId, issueDateTime, dueDateTime) == 4){
        if(memberId == i1.memberId){
            bookId = i1.bookId;
            FILE *bfp = fopen("books.txt", "r");
            if(bfp == NULL){
                fclose(fp);
                puts("Book file open failed!");
                return 1;
            }

            Book b1;
            char line[50];
            while(fscanf(bfp, "ID: %d\nName: %49[^\n]\nAuthor: %49[^\n]\nPrice: %f\nStatus: %s\n", &b1.id, b1.name, b1.author, &b1.price, line) == 5){
                if(strcmp(line, "AVAILABLE") == 0){
                    b1.status = AVAILABLE;
                }
                else{
                    b1.status = ISSUED;
                }

                if(bookId == b1.id && b1.status == ISSUED){
                    found = 1;
                    printf("Book ID: %d\n", bookId);
                    printf("ID: %d\nName: %s\nAuthor: %s\nPrice: %.2f\nStatus: %s\n", b1.id, b1.name, b1.author, b1.price, statusVals[b1.status]);
                }
            }

            fclose(bfp);
        }
    }

    fclose(fp);
    

    if(found == 1){
        puts("Member ID matched successfully!");   
    }
    else{
        puts("No books are currently issued to this member!");
    }

    return 0;
}

int removeIssue(int bookId){

    FILE *fp1 = fopen("issue.txt", "r");
    if(fp1 == NULL){
        puts("Issue file open failed!");
        return 1;
    }

    FILE *fp2 = fopen("temp.txt", "w");
    if(fp2 == NULL){
        puts("Temp file open failed!");
        fclose(fp1);
        return 1;
    }

    Issue i1;
    char issueDateTime[30];
    char dueDateTime[30];

    int issueFound = 0;
    while(fscanf(fp1, "Book ID: %d\nMember ID: %d\nDate & Time: %29[^\n]\nDue Date & Time: %29[^\n]\n", &i1.bookId, &i1.memberId, issueDateTime, dueDateTime) == 4){
        if(bookId != i1.bookId){
            fprintf(fp2, "Book ID: %d\nMember ID: %d\nDate & Time: %s\nDue Date & Time: %s\n", i1.bookId, i1.memberId, issueDateTime, dueDateTime);
        }
        else{
            issueFound = 1;
        }
    }

    fclose(fp1);
    fclose(fp2);

    if(issueFound == 0){
        puts("Issue record not found!");
        remove("temp.txt");
        return 1;
    }

    if(rename("issue.txt", "issue_backup.txt") == 0){
        if(rename("temp.txt", "issue.txt") != 0){
            if(rename("issue_backup.txt", "issue.txt") != 0){
                puts("File rename failed!");
                return 1;
            }
            else{
                puts("Issue removal failed! original file restore successfully!");
            }
        }
        else{
            remove("issue_backup.txt");
            puts("Issue record remove successfully!");
        }
    }
    else{
        puts("Issue backup failed!");
        return 1;
    }

    return 0;
}

void displayStatistics(){
    
    int booksCount = countBooks();
    int membersCount = countMembers();
    int availableBooksCount = countAvailableBooks();
    int issuedBooksCount = countIssuedBooks();

    printf("Total Books: %d\n", booksCount);
    printf("Available Books: %d\n", availableBooksCount);
    printf("Issued Books: %d\n", issuedBooksCount);
    printf("Total Members: %d\n", membersCount);
}

int countBooks(){
    FILE *fp = fopen("books.txt", "r");
    if(fp == NULL){
        puts("Book file open failed!");
        return 1;
    }

    Book b1;
    int bookCount = 0;
    char line[50];
    while(fscanf(fp, "ID: %d\nName: %49[^\n]\nAuthor: %49[^\n]\nPrice: %f\nStatus: %49[^\n]\n", &b1.id, b1.name, b1.author, &b1.price, line) == 5){
        bookCount++;
    }

    fclose(fp);
    return bookCount;
}

int countMembers(){
    FILE *fp = fopen("members.txt", "r");
    if(fp == NULL){
        puts("Member file open failed!");
        return 1;
    }

    Member m1;
    int memberCount = 0;
    while(fscanf(fp, "ID: %d\nName: %49[^\n]\nEmail: %49[^\n]\nPhone No: %19[^\n]\n", &m1.id, m1.name, m1.email, m1.phoneNumber) == 4){
        memberCount++;
    }

    fclose(fp);
    return memberCount;
}

int countAvailableBooks(){
    FILE *fp = fopen("books.txt", "r");
    if(fp == NULL){
        puts("Book file open failed!");
        return 1;
    }

    Book b1;
    char line[50];
    int countAvailableBooks = 0;
    while(fscanf(fp, "ID: %d\nName: %49[^\n]\nAuthor: %49[^\n]\nPrice: %f\nStatus: %49[^\n]\n", &b1.id, b1.name, b1.author, &b1.price, line) == 5){
        if(strcmp(line, "AVAILABLE") == 0){
            countAvailableBooks++;
        }
    }

    fclose(fp);
    return countAvailableBooks;
}

int countIssuedBooks(){
    FILE *fp = fopen("books.txt", "r");
    if(fp == NULL){
        puts("Book file open failed!");
        return 1;
    }

    Book b1;
    char line[50];
    int countIssuedBooks = 0;
    while(fscanf(fp, "ID: %d\nName: %49[^\n]\nAuthor: %49[^\n]\nPrice: %f\nStatus: %49[^\n]\n", &b1.id, b1.name, b1.author, &b1.price, line) == 5){
        if(strcmp(line, "ISSUED") == 0){
            countIssuedBooks++;
        }
    }

    fclose(fp);
    return countIssuedBooks;
}

int displayMemberIssuedBooks(){
    int memberId;
    printf("Enter the member ID: ");
    scanf("%d", &memberId);

    FILE *mfp = fopen("members.txt", "r");
    if(mfp == NULL){
        puts("Member file open failed!");
        return 1;
    }

    Member m1;
    int memberFound = 0;
    while(fscanf(mfp, "ID: %d\nName: %49[^\n]\nEmail: %49[^\n]\nPhone No: %19[^\n]\n", &m1.id, m1.name, m1.email, m1.phoneNumber) == 4){
        if(memberId == m1.id){
            memberFound = 1;
        }
    }

    fclose(mfp);

    if(memberFound == 0){
        puts("Member ID not found!");
        return 1;
    }

    FILE *fp = fopen("issue.txt", "r");
    if(fp == NULL){
        puts("Issue file open failed!");
        return 1;
    }

    Issue i1;

    FILE *bfp = fopen("books.txt", "r");
    if(bfp == NULL){
        puts("Book file open failed!");
        fclose(fp);
        return 1;
    }

    Book b1;
    char issueDateTime[30];
    char dueDateTime[30];
    int bookId;
    int found = 0;
    while(fscanf(fp, "Book ID: %d\nMember ID: %d\nDate & Time: %29[^\n]\nDue Date & Time: %29[^\n]\n", &i1.bookId, &i1.memberId, issueDateTime, dueDateTime) == 4){
        if(memberId == i1.memberId){
            found = 1;
            bookId = i1.bookId;
            char line[50];
            rewind(bfp);
            while(fscanf(bfp, "ID: %d\nName: %49[^\n]\nAuthor: %49[^\n]\nPrice: %f\nStatus: %49[^\n]\n", &b1.id, b1.name, b1.author, &b1.price, line) == 5){
                if(strcmp(line, "AVAILABLE") == 0){
                    b1.status = AVAILABLE;
                }
                else{
                    b1.status = ISSUED;
                }

                if(bookId == b1.id && b1.status == ISSUED){
                    printf("ID: %d\nName: %s\nAuthor: %s\nPrice: %.2f\nStatus: %s\n", b1.id, b1.name, b1.author, b1.price, statusVals[b1.status]);
                }
            }
        }
    }

    fclose(fp);
    fclose(bfp);

    if(found == 1){
        puts("Issued books found to this member!");
    }
    else{
        puts("No books are currently issued to this member!");
    }

    return 0;
}

int countMemberIssuedBooks(int memberId){
    FILE *fp = fopen("issue.txt", "r");
    if(fp == NULL){
        puts("Issue file open failed!");
        return 1;
    }

    Issue i1;
    char issueDateTime[20];
    char dueDateTime[20];

    int bookIssueCount = 0;
    while(fscanf(fp, "Book ID: %d\nMember ID: %d\nDate & Time: %19[^\n]\nDue Date & Time: %19[^\n]\n", &i1.bookId, &i1.memberId, issueDateTime, dueDateTime) == 4){
        if(memberId == i1.memberId){
            bookIssueCount++;
        }
    }

    fclose(fp);

    return bookIssueCount;
}