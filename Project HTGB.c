#include <stdio.h>
#include <string.h>
typedef struct
{
    char roomId[5];
    int type;
    double price;
    int status;
} Room;
typedef struct
{
    char bookId[20];
    char room[5];
    char customerName[50];
    int days;
    double totalCost;
} Booking;
Booking bookings[1000];
int bookingCount = 0;
int globalCounter = 1;
int isRoomExist(Room rooms[], int n, char id[])
{
    for (int i = 0; i < n; i++)
    {
        if (strcmp(rooms[i].roomId, id) == 0)
        {
            return 1;
        }
    }
    return 0;
}
void sampleRoom(Room rooms[], int *n)
{
    Room sample[15] = {
        {"101", 1, 23000, 0},
        {"201", 2, 25000, 0},
        {"301", 1, 60000, 0},
        {"401", 2, 20000, 0},
        {"501", 1, 33000, 0},
        {"102", 2, 54000, 0},
        {"202", 1, 21000, 0},
        {"302", 2, 10000, 0},
        {"402", 1, 10050, 0},
        {"502", 1, 20001, 0},
        {"103", 2, 2000, 0},
        {"203", 2, 300330, 0},
        {"303", 1, 20800, 0},
        {"403", 2, 20200, 0},
        {"503", 1, 70000, 0},
    };

    for (int i = 0; i < 15; i++)
    {
        rooms[*n] = sample[i];
        (*n)++;
    }
}
void addRoom(Room rooms[], int *n)
{
    int num;
    printf("Nhap so luong phong muon them: ");
    while (scanf("%d", &num) != 1 || num <= 0)
    {
        printf("Vui long nhap so nguyen duong");
        while (getchar() != '\n')
            ;
    }
    getchar();
    for (int i = *n; i < *n + num; i++)
    {
        printf("\nNhap ma so phong muon them: ");
        fgets(rooms[i].roomId, sizeof(rooms[i].roomId), stdin);
        rooms[i].roomId[strcspn(rooms[i].roomId, "\n")] = '\0';
        if (isRoomExist(rooms, i, rooms[i].roomId))
        {
            printf("\nSo phong da ton tai");
            i--;
            continue;
        }
        if (strlen(rooms[i].roomId) == 0)
        {
            printf("\nSo phong khong duoc rong");
            i--;
            continue;
        }
        if (strlen(rooms[i].roomId) > 4)
        {
            printf("\nNhap toi da 4 ky tu\n");
            i--;
            continue;
        }
        int valid = 1;
        for (int j = 0; j < strlen(rooms[i].roomId); j++)
        {
            char c = rooms[i].roomId[j];
            if (!((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')))
            {
                valid = 0;
                break;
            }
        }
        if (!valid)
        {
            printf("\nKhong su dung ki tu dac biet\n");
            continue;
        }
        do
        {
            printf("\nNhap kieu phong(1-2): ");
            if (scanf("%d", &rooms[i].type) != 1)
            {
                printf("Loi vui long nhap so nguyen");
                while (getchar() != '\n')
                    ;
                continue;
            }
            getchar();
            if (rooms[i].type != 1 && rooms[i].type != 2)
            {
                printf("Loi!Vui long nhap kieu vong hop le");
                continue;
            }
        } while (rooms[i].type != 1 && rooms[i].type != 2);
        while (1)
        {
            printf("\nNhap gia phong: ");
            int result = scanf("%lf", &rooms[i].price);
            if (result == 1 && result > 0)
            {
                while (getchar() != '\n')
                    ;
                break;
            }
            printf("\nLoi vui long nhap so thuc");
            while (getchar() != '\n')
                ;
        }
        rooms[i].status = 0;
        printf("\nThem phong thanh cong");
    }
    (*n) += num;
}
void deleteChar(char *string, int index)
{
    int length = strlen(string);
    for (int i = index; i < length - 1; i++)
    {
        string[i] = string[i + 1];
    }
    string[length - 1] = '\0';
}
void removeSpace(char *str)
{
    int index = 0;
    while (str[0] == ' ')
    {
        deleteChar(str, index);
    }
}
void editRoom(Room rooms[], int n)
{
    char id[5];
    printf("Nhap ma phong ban muon chinh sua: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = '\0';
    if (strlen(id) == 0)
    {
        printf("Ma phong khong duoc de trong");
        return;
    }
    int found = 0;
    for (int i = 0; i < n; i++)
    {
        if (strcmp(rooms[i].roomId, id) == 0)
        {
            printf("___CAP NHAT THONG TIN_____");
            do
            {
                printf("\nNhap kieu phong(1-2): ");
                if (scanf("%d", &rooms[i].type) != 1)
                {
                    printf("Loi vui long nhap so nguyen");
                    while (getchar() != '\n')
                        ;
                    continue;
                }
                getchar();
                if (rooms[i].type != 1 && rooms[i].type != 2)
                {
                    printf("Loi!Vui long nhap kieu phong hop le");
                }
            } while (rooms[i].type != 1 && rooms[i].type != 2);
            while (1)
            {
                printf("\nNhap gia phong: ");
                int result = scanf("%lf", &rooms[i].price);
                if (result == 1 && result > 0)
                {
                    while (getchar() != '\n')
                        ;
                    break;
                }
                printf("\nLoi vui long nhap so thuc\n");
                while (getchar() != '\n')
                    ;
            }
            printf("Cap nhat thanh cong");
            found = 1;
            break;
        }
    }
    if (!found)
    {
        printf("Khong tim thay phong!");
    }
}
void displayRoom(Room rooms[], int n)
{
    printf("\n_____DANH SACH PHONG______\n");
    int pageSize = 5;
    int totalPage = (n + pageSize - 1) / pageSize;
    int currentPage = 0;
    while (currentPage < totalPage)
    {
        printf("\n====Trang %d/%d======\n", currentPage + 1, totalPage);
        printf("%-10s %-10s %-15s %-15s\n", "Ma phong", "Kieu", "Gia", "Trang thai");
        printf("------------------------------------------------------------\n");
        int start = currentPage * pageSize;
        int end;
        if (start + pageSize < n)
        {
            end = start + pageSize;
        }
        else
        {
            end = n;
        }
        for (int i = start; i < end; i++)
        {
            char statusStr[20];
            if (rooms[i].status == 0)
                strcpy(statusStr, "Trong");
            else if (rooms[i].status == 1)
                strcpy(statusStr, "Dang o");
            else if (rooms[i].status == 2)
                strcpy(statusStr, "Bao tri");
            else
                strcpy(statusStr, "Khong xac dinh");
            printf("%-10s %-10d %-15.2f %-15s\n", rooms[i].roomId, rooms[i].type, rooms[i].price, statusStr);
        }
        char choicepage;
        if (currentPage == 0 && totalPage > 1)
        {
            // Tiep theo
            printf("||An n de sang trang tiep theo||An so trang ma ban muon nhay den(1-%d)||An x de thoat||", totalPage);
            printf("\nLua chon cua ban: ");
            while (scanf("%c", &choicepage) != 1 || (choicepage != 'n' && choicepage != 'x' && !(choicepage >= '1' && choicepage <= '0' + totalPage)))
            {
                printf("Loi!Vui long nhap dung cu phap: ");
                while (getchar() != '\n')
                    ;
            }
            getchar();
            if (choicepage >= '1' && choicepage <= '0' + totalPage)
            {
                currentPage = choicepage - '1';
            }
            else if (choicepage == 'n')
            {
                currentPage++;
            }
            else if (choicepage == 'x')
            {
                break;
            }
        }
        else if (currentPage < totalPage - 1)
        {
            printf("\n||An p de ve trang truoc||An so trang muon nhay den(1-%d)||An x de thoat||", totalPage);
            printf("\nLua chon cua ban: ");
            while (scanf("%c", &choicepage) != 1 || (choicepage != 'p' && choicepage != 'x' && !(choicepage >= '1' && choicepage <= '0' + totalPage)))
            {
                printf("Loi!Vui long nhap dung cu phap: ");
                while (getchar() != '\n')
                    ;
            }
            getchar();
            if (choicepage >= '1' && choicepage <= '0' + totalPage)
            {
                currentPage = choicepage - '1';
            }
            else if (choicepage == 'p')
            {
                currentPage--;
            }
            else if (choicepage == 'x')
            {
                break;
            }
        }
        else if (totalPage > 1)
        {
            printf("\n||An p de lui lai|| An n de sang trang || An so trang ban muon nhay den(1-%d) || An x de thoat||", totalPage);
            printf("\nLua chon cua ban: ");
            while (scanf("%c", &choicepage) != 1 || (choicepage != 'p' && choicepage != 'n' && choicepage != 'x' && !(choicepage >= '1' && choicepage <= '0' + totalPage)))
            {
                printf("\nLoi!Vui long nhap dung cu phap: ");
                while (getchar() != '\n')
                    ;
            }
            getchar();
            if (choicepage >= '1' && choicepage <= '0' + totalPage)
            {
                currentPage = choicepage - '1';
            }
            if (choicepage == 'p')
            {
                currentPage--;
            }
            else if (choicepage == 'n')
            {
                currentPage++;
            }
            else if (choicepage == 'x')
            {
                break;
            }
        }
        else
        {
            printf("An 'x' de thoat: ");
            while (scanf("%c", &choicepage) != 1 || (choicepage != 'x'))
            {
                printf("Loi!Vui long nhap dung cu phap: ");
                while (getchar() != '\n')
                    ;
            }
            getchar();
            break;
        }
    }
    printf("\nHet danh sach\n");
}
void lockRoom(Room rooms[], int n)
{
    char id[5];
    printf("Nhap id phong can bao tri: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = '\0';
    if (strlen(id) == 0)
    {
        printf("\nMa phong khong duoc rong");
        return;
    }
    for (int i = 0; i < n; i++)
    {
        if (strcmp(rooms[i].roomId, id) == 0)
        {
            if (rooms[i].status == 1)
            {
                printf("\nPhong dang co nguoi o!");
                return;
            }
            rooms[i].status = 2;
            printf("\nDa khoa phong %s cho bao tri\n", id);
            return;
        }
    }
    printf("\nKhong tim thay ma phong hop le");
}
void unlockRoom(Room rooms[], int n) {
    char id[5];
    printf("Nhap id phong can mo khoa bao tri: ");
    while (1) {  
        fgets(id, sizeof(id), stdin);
        id[strcspn(id, "\n")] = '\0';
        if (strlen(id) == 0) {
            printf("Ma phong khong duoc de trong\n");
            continue;
        }
        if (strlen(id) > 4) {
            printf("Nhap toi da 4 ky tu\n");
            continue;
        }
        int valid = 1;
        for (int j = 0; j < strlen(id); j++) {
            char c = id[j];
            if (!((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))) {
                valid = 0;
                break;
            }
        }
        if (!valid) {
            printf("Khong su dung ki tu dac biet hoac khoang trang\n");
            continue;
        }
        break;  
    }
    for (int i = 0; i < n; i++) {
        if (strcmp(rooms[i].roomId, id) == 0) {
            if (rooms[i].status != 2) {
                printf("Phong khong dang bao tri\n");
                return;
            }
            rooms[i].status = 0;
            printf("Da mo khoa phong %s\n", id);
            return;
        }
    }
    printf("Khong tim thay phong\n");
}
int isNumber(char s[])
{
    for (int i = 0; s[i] != '\0'; i++)
    {
        if (!isdigit(s[i]))
        {
            return 0;
        }
    }
    return 1;
}
void searchRoom(Room rooms[], int n)
{
    int type;
    int validInput = 0;
    char typeStr[20];
    do
    {
        printf("\nNhap kieu phong can tim (1-2): ");
        fgets(typeStr, sizeof(typeStr), stdin);
        typeStr[strcspn(typeStr, "\n")] = '\0';

        if (strlen(typeStr) == 0)
        {
            printf("Khong duoc de trong!\n");
            continue;
        }

        if (!isNumber(typeStr))
        {
            printf("Loai phong chi duoc nhap chu so!\n");
            continue;
        }

        type = atoi(typeStr);
        if (type != 1 && type != 2)
        {
            printf("Loai phong hop le la 1 hoac 2!\n");
            continue;
        }

        validInput = 1;
    } while (!validInput);
    int found = 0;
    printf("\n_____KET QUA TIM KIEM_____\n");
    for (int i = 0; i < n; i++)
    {
        if (rooms[i].type == type)
        {
            char statusRoom[20];
            if (rooms[i].status == 0)
            {
                strcpy(statusRoom, "Trong");
            }
            else if (rooms[i].status == 1)
            {
                strcpy(statusRoom, "Dang co nguoi o");
            }
            else if (rooms[i].status == 2)
            {
                strcpy(statusRoom, "Dang bao tri");
            }
            else
            {
                strcpy(statusRoom, "Khong xac dinh");
            }
            printf("Ma phong: %s || Kieu phong: %d || Gia phong: %.2f || Trang thai: %s\n",
                   rooms[i].roomId, rooms[i].type, rooms[i].price, statusRoom);
            found = 1;
        }
    }
    if (!found)
    {
        printf("\nKhong tim thay phong nay");
    }
}
void sortRoom(Room rooms[], int n)
{
    if (n == 0)
    {
        printf("Khong co phong de sap xep!\n");
        return;
    }
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - 1 - i; j++)
        {
            if (rooms[j].price < rooms[j + 1].price)
            {
                Room tmp = rooms[j];
                rooms[j] = rooms[j + 1];
                rooms[j + 1] = tmp;
            }
        }
    }

    printf("\nDa sap xep danh sach phong theo gia giam dan");
}
void generateBookId(char *bookId)
{
    bookId[0] = 'B';
    bookId[1] = 'K';
    int num = globalCounter;
    bookId[5] = '\0';
    for (int i = 4; i >= 2; i--)
    {
        bookId[i] = '0' + (num % 10);
        num /= 10;
    }
    globalCounter++;
}
void trimWhitespace(char *str)
{
    int start = 0;
    while (str[start] && isspace((unsigned char)str[start]))
    {
        start++;
    }
    int end = strlen(str) - 1;
    while (end >= start && isspace((unsigned char)str[end]))
    {
        end--;
    }
    int j = 0;
    for (int i = start; i <= end; i++)
    {
        str[j++] = str[i];
    }
    str[j] = '\0';
}
void checkin(Room rooms[], int n, Booking bookings[], int *bookingCount)
{
    char roomId[5];
    char customerName[50];
    int days;
    int found = 0;
    int index;
    printf("\n______CHECK IN KHACH HANG______\n");
    while (1)
    {
        printf("\nNhap ma phong: ");
        fgets(roomId, sizeof(roomId), stdin);
        roomId[strcspn(roomId, "\n")] = '\0';
        if (strlen(roomId) == 0)
        {
            printf("\nMa phong khong duoc de trong");
            return;
        }
        if (strlen(roomId) > 4)
        {
            printf("\nNhap toi da 4 ky tu\n");
            return;
        }
        int valid = 1;
        for (int j = 0; j < strlen(roomId); j++)
        {
            char c = roomId[j];
            if (!((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')))
            {
                valid = 0;
                break;
            }
        }
        if (!valid)
        {
            printf("\nKhong hop le vui long nhap lai(Khong nhap ky tu dac biet)\n");
            continue;
        }
        found = 0;
        for (int i = 0; i < n; i++)
        {
            if (strcmp(rooms[i].roomId, roomId) == 0)
            {
                found = 1;
                index = i;
                break;
            }
        }
        if (!found)
        {
            printf("\nKhong tim thay phong,vui long nhap lai");
            continue;
        }
        if (rooms[index].status == 1)
        {
            printf("\nPhong da co nguoi o!Khong the check in");
            return;
        }
        if (rooms[index].status == 2)
        {
            printf("\nPhong dang bao tri!Khong the check in");
            return;
        }
        break;
    }
    while (1)
    {
        printf("\nNhap ten khach hang: ");
        fgets(customerName, sizeof(customerName), stdin);
        customerName[strcspn(customerName, "\n")] = '\0';
        if (strlen(customerName) == 0)
        {
            printf("\nTen khach hang khong duoc de trong");
            continue;
        }
        trimWhitespace(customerName);
        int empty = 1;
        for (int j = 0; customerName[j] != '\0'; j++)
        {
            if (customerName[j] != ' ' && customerName[j] != '\t')
            {
                empty = 0;
                break;
            }
        }
        if (empty)
        {
            printf("\nKhong duoc nhap khoang trong");
            continue;
        }

        if (empty || strlen(customerName) == 0)
        {
            printf("\nTen khach hang khong duoc de trong hoac chi co khoang trong!\n");
            continue;
        }
        int validName = 1;
        for (int j = 0; j < strlen(customerName); j++)
        {
            char c = customerName[j];
            if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c == ' ')))
            {
                validName = 0;
                break;
            }
        }
        if (!validName)
        {
            printf("\nLoi!Vui long nhap lai");
            continue;
        }
        break;
    }
    while (1)
    {
        printf("\nNhap so ngay thue phong: ");
        if (scanf("%d", &days) == 1 && days > 0)
        {
            getchar();
            break;
        }
        printf("\nVui long nhap so nguyen duong");
        while (getchar() != '\n')
            ;
    }
    Booking newBooking;
    generateBookId(newBooking.bookId);
    strcpy(newBooking.room, roomId);
    strcpy(newBooking.customerName, customerName);
    newBooking.days = days;
    newBooking.totalCost = rooms[index].price * days;
    bookings[*bookingCount] = newBooking;
    (*bookingCount)++;
    rooms[index].status = 1;
    printf("\n_____CHECKIN THANH CONG_____\n");
    printf("Ma dat phong: %s\n", newBooking.bookId);
    printf("Khach hang  : %s\n", newBooking.customerName);
    printf("Phong       : %s\n", roomId);
    printf("Tong tien   : %.2f VND\n", newBooking.totalCost);
    printf("______________________________\n\n");
}
void checkOut(Room rooms[], int n, Booking bookings[], int *bookingCount) {
    char roomId[5];
    printf("\n______CHECK OUT KHACH HANG______\n");
    while (1) {
        printf("Nhap ma phong can check out: ");
        fgets(roomId, sizeof(roomId), stdin);
        roomId[strcspn(roomId, "\n")] = '\0';
        if (strlen(roomId) == 0) {
            printf("Ma phong khong duoc de trong\n");
            continue;
        }
        if (strlen(roomId) > 4) {
            printf("Nhap toi da 4 ky tu\n");
            continue;
        }
        int valid = 1;
        for (int j = 0; j < strlen(roomId); j++) {
            char c = roomId[j];
            if (!((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))) {
                valid = 0;
                break;
            }
        }
        if (!valid) {
            printf("Khong su dung ki tu dac biet hoac khoang trang\n");
            continue;
        }
        break;  
    }
    int roomIndex = -1;
    for (int i = 0; i < n; i++) {
        if (strcmp(rooms[i].roomId, roomId) == 0) {
            roomIndex = i;
            break;
        }
    }
    if (roomIndex == -1) {
        printf("Khong tim thay phong\n");
        return;
    }
    if (rooms[roomIndex].status != 1) {
        printf("Phong khong dang co nguoi o\n");
        return;
    }

    int bookingIndex = -1;
    for (int i = 0; i < *bookingCount; i++) {
        if (strcmp(bookings[i].room, roomId) == 0) {
            bookingIndex = i;
            break;
        }
    }
    if (bookingIndex == -1) {
        printf("Khong tim thay booking cho phong nay\n");
        return;
    }

    for (int i = bookingIndex; i < *bookingCount - 1; i++) {
        bookings[i] = bookings[i + 1];
    }
    (*bookingCount)--;
    rooms[roomIndex].status = 0;
    printf("Check out thanh cong cho phong %s\n", roomId);
}
void viewHistory()
{
    if (bookingCount == 0)
    {
        printf("\nChua co khach nao check-in!\n");
        return;
    }
    printf("\n_____LICH SU THUE PHONG_____\n");
    int pageSize = 10;
    int totalPage = (bookingCount + pageSize - 1) / pageSize;
    int currentPage = 0;
    while (currentPage < totalPage)
    {
        printf("\nTrang %d/%d\n", currentPage + 1, totalPage);
        printf("%-10s %-10s %-25s %-8s %-15s\n", "Ma BK", "Phong", "Khach hang", "Ngay", "Tong tien");
        printf("-----------------------------------------------------------------\n");
        int start = currentPage * pageSize;
        int end;
        if (start + pageSize < bookingCount)
        {
            end = start + pageSize;
        }
        else
        {
            end = bookingCount;
        }
        for (int i = 0; i < end; i++)
        {
            printf("%-10s %-10s %-30s %-8d %-15.2f\n",
                   bookings[i].bookId, bookings[i].room,
                   bookings[i].customerName, bookings[i].days,
                   bookings[i].totalCost);
        }
        char input[20];
        char choicePage;
        if (currentPage == 0 && totalPage > 1)
        {
            printf("||An N(ext) de sang trang tiep theo||An so trang ma ban muon nhay den(1-%d)||An x de thoat||", totalPage);
        }
        else if (currentPage < totalPage - 1)
        {
            printf("||An P(revious) de lui trang||An N(ext) de sang trang||An so trang muon nhay den(1-%d)||An x de thoat", totalPage);
        }
        else if (totalPage > 1)
        {
            printf("||An P(revious) de lui trang||An x de thoat||");
        }
        else
        {
            printf("||An x de thoat||");
        }
        printf("\nLua chon cua ban la: ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0';
        if (strlen(input) == 0)
        {
            printf("\nKhong duoc de trong");
            continue;
        }
        choicePage = input[0];
        if (choicePage == 'n' || choicePage == 'N')
        {
            if (currentPage < totalPage - 1)
                ;
            currentPage++;
        }
        else if (choicePage == 'p' || choicePage == 'P')
        {
            if (currentPage > 0)
                currentPage--;
        }
        else if (choicePage == 'x' || choicePage == 'X')
        {
            break;
        }
        else
        {
            int pageNum = 0;
            int valid = 1;
            int i = 0;
            while (input[i] == ' ' || input[i] == '\t')
                i++;

            if (input[i] == '\0')
            {
                valid = 0;
            }
            else
            {
                while (input[i] != '\0')
                {
                    if (input[i] >= '0' && input[i] <= '9')
                    {
                        pageNum = pageNum * 10 + (input[i] - '0');
                        i++;
                    }
                    else
                    {
                        valid = 0;
                        break;
                    }
                }
            }

            if (valid && pageNum >= 1 && pageNum <= totalPage)
            {
                currentPage = pageNum - 1;
            }
            else
            {
                printf("So trang khong hop le! Chi nhap tu 1 den %d\n", totalPage);
            }
        }
    }

    printf("\nDa thoat lich su thue phong.\n\n");
}
int main()
{
    int n = 0, choice, choiceDev, choiceBook;
    Room rooms[100];
    sampleRoom(rooms, &n);
    do
    {
        printf("\n||______QUAN LY KHACH SAN________||");
        printf("\n||      1.Quan ly phong          ||");
        printf("\n||      2.Quan ly dat phong      ||");
        printf("\n||      3.Tat chuong trinh       ||");
        printf("\n||===============================||");
        printf("\nNhap lua chon cua ban: ");
        scanf("%d", &choiceDev);
        getchar();
        switch (choiceDev)
        {
        case 1:
            do
            {
                printf("\n||__________________======QUAN LY PHONG======___________________||");
                printf("\n||                     1.Them phong moi                         ||");
                printf("\n||                     2.Cap nhap phong                         ||");
                printf("\n||                     3.Bao tri phong                          ||");
                printf("\n||                     4.Mo khoa phong bao tri                  ||");
                printf("\n||                     5.Hien thi danh sach                     ||");
                printf("\n||                     6.Tim kiem                               ||");
                printf("\n||                     7.Sap xep danh sach phong(giam dan)      ||");
                printf("\n||                     8.Quay lai menu chinh                    ||");
                printf("\n||==============================================================||");
                printf("\nLua chon cua ban la: ");
                scanf("%d", &choice);
                getchar();
                switch (choice)
                {
                case 1:
                    addRoom(rooms, &n);
                    break;
                case 2:
                    if (n == 0)
                    {
                        printf("Vui long them phong moi truoc");
                    }
                    else
                    {
                        editRoom(rooms, n);
                    }
                    break;
                case 3:
                    if (n == 0)
                    {
                        printf("Khong co phong nao de bao tri");
                    }
                    lockRoom(rooms, n);
                    break;
                case 4:
                    if(n==0){
                        printf("Khong co phong bao tri");
                    }
                    unlockRoom(rooms,n);
                    break;
                case 5:
                    if (n == 0)
                    {
                        printf("Khong co phong vui long nhap lai");
                    }
                    displayRoom(rooms, n);
                    break;
                case 6:
                    if (n == 0)
                    {
                        printf("Chua co du lieu phong");
                    }
                    searchRoom(rooms, n);
                    break;
                case 7:
                    if (n == 0)
                        printf("Khong co phong nao");
                    else
                        sortRoom(rooms, n);
                    break;
                case 8:
                    printf("Dang quay ve menu chinh");
                    break;
                default:
                    printf("Lua chon khong hop le vui long chon lai");
                    break;
                }
            } while (choice != 8);
            break;
        case 2:
            do
            {
                printf("\n||________QUAN LY BOOKING________||");
                printf("\n||        1.Check in             ||");
                printf("\n||        2.Lich su thue         ||");
                printf("\n||        3.Check out            ||");
                printf("\n||        4.Thoat ve menu        ||");
                printf("\n||_______________________________||");
                printf("\nLua chon cua ban la: ");
                scanf("%d", &choiceBook);
                getchar();
                switch (choiceBook)
                {
                case 1:
                    checkin(rooms, n, bookings, &bookingCount);
                    break;
                case 2:
                    viewHistory();
                    break;
                case 3:
                    checkOut(rooms,n,bookings,&bookingCount);
                    break;
                case 4:
                    printf("Dang quay ve menu chinh");
                    break;

                default:
                    printf("Lua chon khong hop le vui long nhap lai");
                    break;
                }

            } while (choiceBook != 4);
            break;
        default:
            printf("Khong hop le vui long nhap lai");
            break;
        }

    } while (choiceDev != 3);
    return 0;
}