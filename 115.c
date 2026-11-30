#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX 100
#define LIMIT 3
#define LOAN_DAYS 14
#define FINE_RATE 5

typedef struct {
    int id, total, available;
    char title[100], author[100];
} Book;

typedef struct {
    int id, studentId, borrowed, fine;
    char name[100], course[50];
} Member;

typedef struct {
    int bookId, memberId;
    time_t dueDate;
} Issue;

Book books[MAX];
Member members[MAX];
Issue issues[300];

int bookCount=0, memberCount=0, issueCount=0;

int findBook(int id) {
    int i;
    for(i=0; i<bookCount; i++)
        if(books[i].id==id)
            return i;
    return -1;
}

int findMember(int id) {
    int i;
    for(i=0; i<memberCount; i++)
        if(members[i].id==id)
            return i;
    return -1;
}

int findIssue(int memberId, int bookId) {
    int i;
    for(i=0; i<issueCount; i++)
        if(issues[i].memberId==memberId && issues[i].bookId==bookId)
            return i;
    return -1;
}

void saveData() {
    FILE *fp=fopen("library.dat","wb");
    if(fp==NULL) return;

    fwrite(&bookCount,sizeof(int),1,fp);
    fwrite(books,sizeof(Book),bookCount,fp);
    fwrite(&memberCount,sizeof(int),1,fp);
    fwrite(members,sizeof(Member),memberCount,fp);
    fwrite(&issueCount,sizeof(int),1,fp);
    fwrite(issues,sizeof(Issue),issueCount,fp);

    fclose(fp);
}

void loadData() {
    FILE *fp=fopen("library.dat","rb");
    if(fp==NULL) return;

    fread(&bookCount,sizeof(int),1,fp);
    fread(books,sizeof(Book),bookCount,fp);
    fread(&memberCount,sizeof(int),1,fp);
    fread(members,sizeof(Member),memberCount,fp);
    fread(&issueCount,sizeof(int),1,fp);
    fread(issues,sizeof(Issue),issueCount,fp);

    fclose(fp);
}

void addHistory(char action[], int memberId, int bookId, int amount) {
    FILE *fp=fopen("history.txt","a");
    if(fp==NULL) return;

    fprintf(fp,"%s | Member:%d | Book:%d | Amount:Rs.%d\n",
            action,memberId,bookId,amount);
    fclose(fp);
}

void addBook() {
    Book b;

    printf("Enter Book ID: ");
    scanf("%d",&b.id);

    if(findBook(b.id)!=-1) {
        printf("Book ID already exists.\n");
        return;
    }

    printf("Enter Title: ");
    scanf(" %[^\n]",b.title);

    printf("Enter Author: ");
    scanf(" %[^\n]",b.author);

    printf("Enter Total Copies: ");
    scanf("%d",&b.total);

    if(b.total<=0) {
        printf("Invalid copies.\n");
        return;
    }

    b.available=b.total;
    books[bookCount]=b;
    bookCount++;

    saveData();
    printf("Book added successfully.\n");
}

void displayBooks(int availableOnly) {
    int i, found=0;

    for(i=0; i<bookCount; i++) {
        if(availableOnly==1 && books[i].available==0)
            continue;

        printf("\nID:%d | Title:%s | Author:%s\n",
               books[i].id,books[i].title,books[i].author);
        printf("Total:%d | Available:%d\n",
               books[i].total,books[i].available);
        found=1;
    }

    if(found==0)
        printf("No books found.\n");
}

void searchBook() {
    int choice, id, i, found=0;
    char title[100];

    printf("1.Search by ID\n2.Search by Title\nChoice: ");
    scanf("%d",&choice);

    if(choice==1) {
        printf("Enter Book ID: ");
        scanf("%d",&id);

        i=findBook(id);

        if(i==-1)
            printf("Book not found.\n");
        else
            printf("%s by %s | Available:%d\n",
                   books[i].title,books[i].author,books[i].available);
    }

    else if(choice==2) {
        printf("Enter Title: ");
        scanf(" %[^\n]",title);

        for(i=0; i<bookCount; i++) {
            if(strcmp(books[i].title,title)==0) {
                printf("ID:%d | %s | Available:%d\n",
                       books[i].id,books[i].title,books[i].available);
                found=1;
            }
        }

        if(found==0)
            printf("Book not found.\n");
    }

    else
        printf("Invalid choice.\n");
}

void updateBook() {
    int id, i, total, issued;

    printf("Enter Book ID: ");
    scanf("%d",&id);

    i=findBook(id);

    if(i==-1) {
        printf("Book not found.\n");
        return;
    }

    printf("New Title: ");
    scanf(" %[^\n]",books[i].title);

    printf("New Author: ");
    scanf(" %[^\n]",books[i].author);

    printf("New Total Copies: ");
    scanf("%d",&total);

    issued=books[i].total-books[i].available;

    if(total<issued || total<=0) {
        printf("Invalid copies.\n");
        return;
    }

    books[i].total=total;
    books[i].available=total-issued;

    saveData();
    printf("Book updated.\n");
}

void deleteBook() {
    int id, i, j;

    printf("Enter Book ID: ");
    scanf("%d",&id);

    i=findBook(id);

    if(i==-1) {
        printf("Book not found.\n");
        return;
    }

    if(books[i].available!=books[i].total) {
        printf("Book is currently issued.\n");
        return;
    }

    for(j=i; j<bookCount-1; j++)
        books[j]=books[j+1];

    bookCount--;
    saveData();

    printf("Book deleted.\n");
}

void registerMember() {
    Member m;
    int i;

    printf("Membership ID: ");
    scanf("%d",&m.id);

    if(findMember(m.id)!=-1) {
        printf("Member already exists.\n");
        return;
    }

    printf("Student ID: ");
    scanf("%d",&m.studentId);

    for(i=0; i<memberCount; i++) {
        if(members[i].studentId==m.studentId) {
            printf("Student already registered.\n");
            return;
        }
    }

    printf("Name: ");
    scanf(" %[^\n]",m.name);

    printf("Course: ");
    scanf(" %[^\n]",m.course);

    m.borrowed=0;
    m.fine=0;

    members[memberCount]=m;
    memberCount++;

    saveData();
    printf("Member registered.\n");
}

void showMember(int i) {
    printf("\nID:%d | Student ID:%d | Name:%s | Course:%s\n",
           members[i].id,members[i].studentId,
           members[i].name,members[i].course);

    printf("Borrowed:%d | Fine:Rs.%d\n",
           members[i].borrowed,members[i].fine);
}

void displayMembers() {
    int i;

    if(memberCount==0) {
        printf("No members found.\n");
        return;
    }

    for(i=0; i<memberCount; i++)
        showMember(i);
}

void searchMember() {
    int id, i;

    printf("Membership ID: ");
    scanf("%d",&id);

    i=findMember(id);

    if(i==-1)
        printf("Member not found.\n");
    else
        showMember(i);
}

void updateMember() {
    int id, i;

    printf("Membership ID: ");
    scanf("%d",&id);

    i=findMember(id);

    if(i==-1) {
        printf("Member not found.\n");
        return;
    }

    printf("New Name: ");
    scanf(" %[^\n]",members[i].name);

    printf("New Course: ");
    scanf(" %[^\n]",members[i].course);

    saveData();
    printf("Member updated.\n");
}

void deleteMember() {
    int id, i, j;

    printf("Membership ID: ");
    scanf("%d",&id);

    i=findMember(id);

    if(i==-1) {
        printf("Member not found.\n");
        return;
    }

    if(members[i].borrowed>0 || members[i].fine>0) {
        printf("Return books and pay fine first.\n");
        return;
    }

    for(j=i; j<memberCount-1; j++)
        members[j]=members[j+1];

    memberCount--;
    saveData();

    printf("Member deleted.\n");
}

void issueBook() {
    int memberId, bookId, m, b;
    struct tm *date;

    printf("Membership ID: ");
    scanf("%d",&memberId);

    m=findMember(memberId);

    if(m==-1) {
        printf("Member not found.\n");
        return;
    }

    if(members[m].fine>0) {
        printf("Pay fine first.\n");
        return;
    }

    if(members[m].borrowed>=LIMIT) {
        printf("3-book limit reached.\n");
        return;
    }

    printf("Book ID: ");
    scanf("%d",&bookId);

    b=findBook(bookId);

    if(b==-1 || books[b].available==0) {
        printf("Book not available.\n");
        return;
    }

    if(findIssue(memberId,bookId)!=-1) {
        printf("Book already issued.\n");
        return;
    }

    issues[issueCount].memberId=memberId;
    issues[issueCount].bookId=bookId;
    issues[issueCount].dueDate=time(NULL)+LOAN_DAYS*24*60*60;

    date=localtime(&issues[issueCount].dueDate);

    issueCount++;
    books[b].available--;
    members[m].borrowed++;

    saveData();
    addHistory("ISSUE",memberId,bookId,0);

    printf("Book issued successfully.\n");

    if(date!=NULL)
        printf("Due Date:%02d/%02d/%04d\n",
               date->tm_mday,date->tm_mon+1,date->tm_year+1900);
}

void returnBook() {
    int memberId, bookId, m, b, i, j;
    int days=0, fine=0;
    double late;

    printf("Membership ID: ");
    scanf("%d",&memberId);

    printf("Book ID: ");
    scanf("%d",&bookId);

    m=findMember(memberId);
    b=findBook(bookId);
    i=findIssue(memberId,bookId);

    if(m==-1 || b==-1 || i==-1) {
        printf("Invalid member or book.\n");
        return;
    }

    late=difftime(time(NULL),issues[i].dueDate);

    if(late>0) {
        days=(int)(late/86400)+1;
        fine=days*FINE_RATE;
        members[m].fine+=fine;

        printf("Late Days:%d | Fine:Rs.%d\n",days,fine);
    }
    else
        printf("No fine.\n");

    books[b].available++;
    members[m].borrowed--;

    for(j=i; j<issueCount-1; j++)
        issues[j]=issues[j+1];

    issueCount--;

    saveData();
    addHistory("RETURN",memberId,bookId,fine);

    printf("Book returned.\n");
}

void showIssues(int memberOnly) {
    int memberId=0, i, b, found=0;

    if(memberOnly==1) {
        printf("Membership ID: ");
        scanf("%d",&memberId);
    }

    for(i=0; i<issueCount; i++) {
        if(memberOnly==1 && issues[i].memberId!=memberId)
            continue;

        b=findBook(issues[i].bookId);

        printf("Member:%d | Book:%d",
               issues[i].memberId,issues[i].bookId);

        if(b!=-1)
            printf(" | %s",books[b].title);

        printf("\n");
        found=1;
    }

    if(found==0)
        printf("No issued books.\n");
}

void payFine() {
    int id, i, amount;

    printf("Membership ID: ");
    scanf("%d",&id);

    i=findMember(id);

    if(i==-1 || members[i].fine==0) {
        printf("No fine found.\n");
        return;
    }

    printf("Fine:Rs.%d\n",members[i].fine);
    printf("Payment: ");
    scanf("%d",&amount);

    if(amount<=0 || amount>members[i].fine) {
        printf("Invalid amount.\n");
        return;
    }

    members[i].fine-=amount;

    saveData();
    addHistory("FINE PAYMENT",id,0,amount);

    printf("Remaining Fine:Rs.%d\n",members[i].fine);
}

void showHistory() {
    FILE *fp=fopen("history.txt","r");
    char line[200];

    if(fp==NULL) {
        printf("No history.\n");
        return;
    }

    while(fgets(line,sizeof(line),fp)!=NULL)
        printf("%s",line);

    fclose(fp);
}

int main() {
    int choice;

    loadData();

    do {
        printf("\n===== LIBRARY MANAGEMENT =====\n");
        printf("1.Add Book          2.Display Books\n");
        printf("3.Search Book       4.Update Book\n");
        printf("5.Delete Book       6.Register Member\n");
        printf("7.Display Members   8.Search Member\n");
        printf("9.Update Member    10.Delete Member\n");
        printf("11.Issue Book      12.Return Book\n");
        printf("13.Available Books 14.Issued Books\n");
        printf("15.Member Loans    16.Pay Fine\n");
        printf("17.History         18.Exit\n");
        printf("Enter Choice: ");
        scanf("%d",&choice);

        switch(choice) {
            case 1: addBook(); break;
            case 2: displayBooks(0); break;
            case 3: searchBook(); break;
            case 4: updateBook(); break;
            case 5: deleteBook(); break;
            case 6: registerMember(); break;
            case 7: displayMembers(); break;
            case 8: searchMember(); break;
            case 9: updateMember(); break;
            case 10: deleteMember(); break;
            case 11: issueBook(); break;
            case 12: returnBook(); break;
            case 13: displayBooks(1); break;
            case 14: showIssues(0); break;
            case 15: showIssues(1); break;
            case 16: payFine(); break;
            case 17: showHistory(); break;
            case 18: printf("Thank you!\n"); break;
            default: printf("Invalid choice.\n");
        }

    } while(choice!=18);

    return 0;
}