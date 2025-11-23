#include <stdio.h>
#include <string.h>
struct Student {
    char name[50];
    int age;
    float grade;
};
void inputInformation(struct Student students[],int *length){
    printf("Nhap so luong sinh vien:");
    scanf("%d",length);
    getchar();
    for (int i = 0; i < *length; i++) {
        printf("Nhap ten: ");
        fgets(students[i].name, sizeof(students[i].name), stdin);
        students[i].name[strcspn(students[i].name, "\n")]='\0';
        printf("Nhap tuoi: ");
        scanf("%d", &students[i].age);
        getchar();
        printf("Nhap diem trung binh: ");
        scanf("%f",&students[i].grade);
        getchar();
    }
}
void printInformation(struct Student students[], int length){
    printf("\n----- Thong tin sinh vien -----\n");
    for (int i = 0; i < length; i++){
        printf("STT: %d | Ten: %s | Tuoi: %d | Diem trung binh: %.2f ",
        i + 1, students[i].name, students[i].age, students[i].grade);
        printf("\n-----------------------------\n");
    }
}

void averageGrade(struct Student students[], int length, float *average) {
    float sum = 0;
    for (int i = 0; i < length; i++) {
        sum += students[i].grade;
    }
    *average = sum / length;
    printf("Diem trung binh cua tat ca sinh vien: %.2f\n",*average);
}
  
int main(void){
    struct Student students[100];
    int length = 0;
    float average = 0;
    int choice;
    do {
        printf("\n======== MENU ========\n");
        printf("1.Nhap thong tin sinh vien\n");
        printf("2.Hien thi thong tin\n");
        printf("3.Tinh diem trung binh tat ca sinh vien\n");
        printf("4.Thoat\n");
        printf("Lua chon cua ban:");
        scanf("%d",&choice);
        switch (choice) {
        case 1:
            inputInformation(students,&length);
            break;
        case 2:
            printInformation(students,length);
            break;
        case 3:
            averageGrade(students,length,&average);
            break;
        case 4:
            printf("Thoat chuong trinh...\n");
            break;
        default:
            printf("Lua chon khong hop le!\n");
            break;
        }
    } while (choice != 4);
    return 0;
}
