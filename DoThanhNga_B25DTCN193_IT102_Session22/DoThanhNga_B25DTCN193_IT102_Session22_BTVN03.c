#include <stdio.h>
#include <string.h>
struct Date {
    int day;
    int month;
    int year;
};
struct Student {
    char id[20];
    char fullName[50];
    struct Date birthDate;
    char address[100];
    char phoneNumber[20];
};
void inputStudent(struct Student *sv) {
    getchar();
    printf("Nhập mã sinh viên: ");
    fgets((*sv).id, sizeof((*sv).id), stdin);
    (*sv).id[strcspn((*sv).id, "\n")] = '\0';
    printf("Nhập họ và tên: ");
    fgets((*sv).fullName, sizeof((*sv).fullName), stdin);
    (*sv).fullName[strcspn((*sv).fullName, "\n")] = '\0';
    printf("Nhập ngày tháng năm sinh: ");
    scanf("%d %d %d", &(*sv).birthDate.day, &(*sv).birthDate.month, &(*sv).birthDate.year);
    getchar();
    printf("Nhập địa chỉ: ");
    fgets((*sv).address, sizeof((*sv).address), stdin);
    (*sv).address[strcspn((*sv).address, "\n")] = '\0';
    getchar();
    printf("Nhập số điện thoại: ");
    fgets((*sv).phoneNumber, sizeof((*sv).phoneNumber), stdin);
    (*sv).phoneNumber[strcspn((*sv).phoneNumber, "\n")] = '\0';
}

void printStudent(struct Student sv) {
    printf("Mã SV: %s | Họ và tên : %s | Ngày sinh: %02d/%02d/%04d | Địa chỉ: %s | Số điện thoại: %s " ,sv.id,sv.fullName,sv.birthDate.day,sv.birthDate.month, sv.birthDate.year,sv.address,sv.phoneNumber);
    }
void printStudentList(struct Student list[], int count) {
    if (count == 0) {
        printf("Danh sách rỗng!\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        printStudent(list[i]);
    }
}
int findById(struct Student list[], int count, char id[]) {
    for (int i = 0; i < count; i++) {
        if (strcmp(list[i].id, id) == 0)
            return i;
    }
    return -1;
}
void addStudent(struct Student list[], int *count) {
    printf("\n--- Nhập sinh viên mới ---\n");
    inputStudent(&list[*count]);
    (*count)++;
    printf("Đã thêm sinh viên!\n");
}
void deleteStudent(struct Student list[], int *count) {
    char id[20];
    getchar();
    printf("Nhập mã sinh viên cần xóa: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = '\0';
    int pos = findById(list, *count, id);
    if (pos == -1) {
        printf("Không tìm thấy sinh viên!\n");
        return;
    }
    for (int i = pos; i < *count - 1; i++)
        list[i] = list[i + 1];

    (*count)--;
    printf("Xóa sinh viên thành công!\n");
}
void updateStudent(struct Student list[], int count) {
    char id[20];
    getchar();
    printf("Nhập mã sinh viên cần cập nhật: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = '\0';
    int pos = findById(list, count, id);
    if (pos == -1) {
        printf("Không tìm thấy sinh viên!\n");
        return;
    }
    printf("Nhập thông tin mới:\n");
    inputStudent(&list[pos]);
}

void sortByName(struct Student list[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (strcmp(list[i].fullName, list[j].fullName) > 0) {
                struct Student temp = list[i];
                list[i] = list[j];
                list[j] = temp;
            }
        }
    }
    printf("Đã sắp xếp theo họ tên A-Z!\n");
}

void searchStudentById(struct Student list[], int count) {
    char id[20];
    getchar();
    printf("Nhập mã sinh viên cần tìm: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = '\0';

    int pos = findById(list, count, id);
    if (pos == -1)
        printf("Không tìm thấy sinh viên!\n");
    else
        printStudent(list[pos]);
}

int main(void) {
    struct Student list[100];
    int count = 0;
    int choice;

    do {
        printf("\n========= MENU =========\n");
        printf("1. Nhập thông tin sinh viên\n");
        printf("2. Hiển thị danh sách sinh viên\n");
        printf("3. Thêm sinh viên vào cuối danh sách\n");
        printf("4. Xóa sinh viên theo mã\n");
        printf("5. Cập nhật sinh viên theo mã\n");
        printf("6. Sắp xếp sinh viên theo họ tên (A-Z)\n");
        printf("7. Tìm kiếm sinh viên theo mã\n");
        printf("8. Thoát\n");
        printf("Lựa chọn của bạn: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                inputStudent(&list[count++]);
                break;
            case 2:
                printStudentList(list, count);
                break;
            case 3:
                addStudent(list, &count);
                break;
            case 4:
                deleteStudent(list, &count);
                break;
            case 5:
                updateStudent(list, count);
                break;
            case 6:
                sortByName(list, count);
                break;
            case 7:
                searchStudentById(list, count);
                break;
            case 8:
                printf("Thoát chương trình...\n");
                break;
            default:
                printf("Lựa chọn không hợp lệ!\n");
        }

    } while (choice != 8);
    return 0;
}

