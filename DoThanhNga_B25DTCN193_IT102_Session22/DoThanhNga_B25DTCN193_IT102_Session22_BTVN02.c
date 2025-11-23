#include <stdio.h>
#include <string.h>
struct Contact {
    char name[50];
    char phoneNumber[15];
    char email[50];
};
void inputContact(struct Contact members[],int *length){
    printf("Nhap so luong thanh vien:");
    scanf("%d",length);
    getchar();
    for (int i = 0; i < *length; i++) {
        printf("Nhap ten: ");
        fgets(members[i].name, sizeof(members[i].name), stdin);
        members[i].name[strcspn(members[i].name, "\n")]='\0';
        printf("Nhap so dien thoai: ");
        fgets(members[i].phoneNumber, sizeof(members[i].phoneNumber), stdin);
        members[i].phoneNumber[strcspn(members[i].phoneNumber, "\n")]='\0';
        printf("Nhap email: ");
        fgets(members[i].email, sizeof(members[i].email), stdin);
        members[i].email[strcspn(members[i].email, "\n")]='\0';
    }
}
void addContact(struct Contact members[], int *length) {
    printf("Nhap ten:");
    fgets(members[*length].name, sizeof(members[*length].name), stdin);
    members[*length].name[strcspn(members[*length].name, "\n")]='\0';
    fflush(stdin);
    printf("Nhap so dien thoai:");
    fgets(members[*length].phoneNumber, sizeof(members[*length].phoneNumber), stdin);
    members[*length].phoneNumber[strcspn(members[*length].phoneNumber, "\n")]='\0';
    fflush(stdin);
    printf("Nhap email:");
    fgets(members[*length].email, sizeof(members[*length].email), stdin);
    members[*length].email[strcspn(members[*length].email, "\n")]='\0';
    fflush(stdin);
    (*length)++;
    printf("Da them thanh cong!");
}
void printContact(struct Contact members[], int length){
    printf("\n----- Thong tin lien he -----\n");
    for (int i = 0; i < length; i++){
        printf("STT: %d | Ten: %s | SDT: %s | Email: %s ",
        i + 1, members[i].name, members[i].phoneNumber, members[i].email);
        printf("\n-----------------------------\n");
    }
}
void searchName(struct Contact members[],int *length){
    char key[50];
    printf("Nhap ten muon tim: ");
    getchar();
    fgets(key, sizeof(key), stdin);
    key[strcspn(key, "\n")] = '\0';
    int found = 0;
        for (int i = 0; i < *length; i++) {
            if (strcasecmp(members[i].name, key) == 0) {
                printf("\nTim thay!\n");
                printf("Ten: %s\n", members[i].name);
                printf("SDT: %s\n", members[i].phoneNumber);
                printf("Email: %s\n", members[i].email);
                found = 1;
                break;
            }
        }

        if (!found)
            printf("Khong tim thay lien he!\n");
    }
void deleteContact(struct Contact members[], int *length) {
        char key[50];
        printf("Nhap ten muon xoa: ");
        getchar();
        fgets(key, sizeof(key), stdin);
        key[strcspn(key, "\n")] = '\0';

        for (int i = 0; i < *length; i++) {
            if (strcasecmp(members[i].name, key) == 0) {
                // Dời phần tử phía sau lên
                for (int j = i; j < *length - 1; j++) {
                    members[j] = members[j + 1];
                }
                (*length)--;
                printf("Da xoa lien he thanh cong!\n");
                return;
            }
        }

        printf("Khong tim thay lien he de xoa!\n");
    }
    
int main(void){
    struct Contact members[100];
    int length = 0;
    int choice;
    do {
        printf("\n======== MENU ========\n");
        printf("1.Nhập liên hệ.\n");
        printf("2.Thêm liên hệ mới.\n");
        printf("3.Hiển thị tất cả liên hệ.\n");
        printf("4.Tìm kiếm theo tên.\n");
        printf("5.Xóa liên hệ theo tên.\n");
        printf("6.Thoat\n");
        printf("Lua chon cua ban:");
        scanf("%d",&choice);
        getchar();
        switch (choice) {
            case 1:
                inputContact(members,&length);
                break;
            case 2:
                addContact(members,&length);
                break;
            case 3:
                printContact(members,length);
                break;
            case 4:
                searchName(members,&length);
                break;
            case 5:
                deleteContact(members,&length);
                break;
            case 6:
                printf("Thoat chuong trinh...\n");
                break;
            default:
                printf("Lua chon khong hop le!\n");
                break;
        }
    } while (choice != 6);
    return 0;
}
