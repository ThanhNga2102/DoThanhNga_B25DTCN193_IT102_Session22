#include <stdio.h>
#include <string.h>

struct Date {
    int day;
    int month;
    int year;
};

struct Order {
    char orderId[20];
    char customerName[50];
    struct Date orderDate;
    double totalAmount;
    char status[20];
};

void inputOrder(struct Order *order) {
    getchar();
    printf("Nhập mã đơn hàng: ");
    fgets((*order).orderId, sizeof((*order).orderId), stdin);
    (*order).orderId[strcspn((*order).orderId, "\n")] = '\0';

    printf("Nhập tên khách hàng: ");
    fgets((*order).customerName, sizeof((*order).customerName), stdin);
    (*order).customerName[strcspn((*order).customerName, "\n")] = '\0';
    printf("Nhập ngày đặt hàng (dd mm yyyy): ");
    scanf("%d %d %d", &(*order).orderDate.day, &(*order).orderDate.month, &(*order).orderDate.year);
    getchar();
    printf("Nhập tổng tiền: ");
    scanf("%lf", &(*order).totalAmount);
    getchar();
    printf("Nhập trạng thái đơn hàng (Đang xử lý / Đã giao / Hủy): ");
    fgets((*order).status, sizeof((*order).status), stdin);
    (*order).status[strcspn((*order).status, "\n")] = '\0';
}
void printOrder(struct Order order) {
    printf("\nMã đơn hàng    : %s\n", order.orderId);
    printf("Tên khách hàng : %s\n", order.customerName);
    printf("Ngày đặt hàng  : %02d/%02d/%04d\n", order.orderDate.day, order.orderDate.month, order.orderDate.year);
    printf("Tổng tiền      : %.2lf\n", order.totalAmount);
    printf("Trạng thái     : %s\n", order.status);
}
void printOrderList(struct Order list[], int count) {
    if (count == 0) {
        printf("Danh sách đơn hàng rỗng!\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        printOrder(list[i]);
    }
}
int findOrderById(struct Order list[], int count, char orderId[]) {
    for (int i = 0; i < count; i++) {
        if (strcmp(list[i].orderId, orderId) == 0)
            return i;
    }
    return -1;
}
void addOrder(struct Order list[], int *count) {
    printf("\n--- Nhập đơn hàng mới ---\n");
    inputOrder(&list[*count]);
    (*count)++;
    printf("Đã thêm đơn hàng!\n");
}

void deleteOrder(struct Order list[], int *count) {
    char orderId[20];
    getchar();
    printf("Nhập mã đơn hàng cần xóa: ");
    fgets(orderId, sizeof(orderId), stdin);
    orderId[strcspn(orderId, "\n")] = '\0';
    int pos = findOrderById(list, *count, orderId);
    if (pos == -1) {
        printf("Không tìm thấy đơn hàng!\n");
        return;
    }
    for (int i = pos; i < *count - 1; i++)
        list[i] = list[i + 1];

    (*count)--;
    printf("Xóa đơn hàng thành công!\n");
}
void updateOrderStatus(struct Order list[], int count) {
    char orderId[20];
    getchar();
    printf("Nhập mã đơn hàng cần cập nhật trạng thái: ");
    fgets(orderId, sizeof(orderId), stdin);
    orderId[strcspn(orderId, "\n")] = '\0';

    int pos = findOrderById(list, count, orderId);
    if (pos == -1) {
        printf("Không tìm thấy đơn hàng!\n");
        return;
    }
    printf("Nhập trạng thái mới (Đang xử lý / Đã giao / Hủy): ");
    fgets(list[pos].status, sizeof(list[pos].status), stdin);
    list[pos].status[strcspn(list[pos].status, "\n")] = '\0';
    printf("Cập nhật trạng thái thành công!\n");
}
void sortOrdersByTotal(struct Order list[], int count, int ascending) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            int condition = ascending ? list[i].totalAmount > list[j].totalAmount
                                      : list[i].totalAmount < list[j].totalAmount;
            if (condition) {
                struct Order temp = list[i];
                list[i] = list[j];
                list[j] = temp;
            }
        }
    }
    printf("Đã sắp xếp theo tổng tiền %s!\n", ascending ? "tăng dần" : "giảm dần");
}
void searchOrderById(struct Order list[], int count) {
    char orderId[20];
    getchar();
    printf("Nhập mã đơn hàng cần tìm: ");
    fgets(orderId, sizeof(orderId), stdin);
    orderId[strcspn(orderId, "\n")] = '\0';

    int pos = findOrderById(list, count, orderId);
    if (pos == -1)
        printf("Không tìm thấy đơn hàng!\n");
    else
        printOrder(list[pos]);
}
int main(void) {
    struct Order list[100];
    int count = 0;
    int choice;
    do {
        printf("\n========= MENU QUẢN LÝ ĐƠN HÀNG =========\n");
        printf("1. Nhập thông tin đơn hàng\n");
        printf("2. Hiển thị danh sách đơn hàng\n");
        printf("3. Thêm đơn hàng mới\n");
        printf("4. Xóa đơn hàng theo mã\n");
        printf("5. Cập nhật trạng thái đơn hàng\n");
        printf("6. Sắp xếp đơn hàng theo tổng tiền\n");
        printf("7. Tìm kiếm đơn hàng theo mã\n");
        printf("8. Thoát\n");
        printf("Lựa chọn của bạn: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                inputOrder(&list[count++]);
                break;
            case 2:
                printOrderList(list, count);
                break;
            case 3:
                addOrder(list, &count);
                break;
            case 4:
                deleteOrder(list, &count);
                break;
            case 5:
                updateOrderStatus(list, count);
                break;
            case 6: {
                int order;
                printf("Chọn 1: Tăng dần, 2: Giảm dần: ");
                scanf("%d", &order);
                sortOrdersByTotal(list, count, order == 1);
                break;
            }
            case 7:
                searchOrderById(list, count); break;
            case 8:
                printf("Thoát chương trình...\n"); break;
            default:
                printf("Lựa chọn không hợp lệ!\n");
        }

    } while (choice != 8);
    return 0;
}

