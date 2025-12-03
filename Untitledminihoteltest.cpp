#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>


#define MAX_ROOMS 100  
#define MAX_BOOKINGS 500
#define PAGE_SIZE 10


typedef struct {
    char roomId[5];    
    int type;
    double price;
    int status;
} Room;

typedef struct {
    char bookId[20];     
    char roomId[5];
    char customerName[50];
    int days;
    double totalCost;
} Booking;

Room rooms[MAX_ROOMS];
Booking bookings[MAX_BOOKINGS];
int roomCount = 0;
int bookingCount = 0;
long long nextBookingId = 100000;

const char* getStatusString(int status) {
    switch (status) {
        case 0: return "Trong";
        case 1: return "Dang o";
        case 2: return "Bao tri";
        default: return "Khong xac dinh";
    }
}

const char* getTypeString(int type) {
    return (type == 1) ? "Don" : (type == 2) ? "Doi" : "Loi";
}

int findRoomIndex(const char* id) {
    for (int i = 0; i < roomCount; i++) {
        if (strcmp(rooms[i].roomId, id) == 0) {
            return i;
        }
    }
    return -1;
}

void generateBookingId(char* idBuffer) {
    sprintf(idBuffer, "B%lld", nextBookingId++);
}

int compareRoomsByPrice(const void *a, const void *b) {
    Room *roomA = (Room *)a;
    Room *roomB = (Room *)b;
    if (roomA->price < roomB->price) return 1;
    if (roomA->price > roomB->price) return -1;
    return 0;
}

void F01_CreateNewRoom() {
    if (roomCount >= MAX_ROOMS) {
        printf("Loi: Da dat gioi han so luong phong (%d).\n", MAX_ROOMS);
        return;
    }

    Room newRoom;
    printf("\n--- 1: Them phong moi ---\n");

    do {
        printf("Nhap so phong (3-4 ky tu, VD: 306): ");
        scanf("%s", newRoom.roomId);
        if (strlen(newRoom.roomId) == 0) {
            printf("Thong bao Loi: So phong khong duoc de trong!\n");
            continue;
        }
        if (strlen(newRoom.roomId) > 4) {
        	printf("Thong bao loi: so phong khong duoc vuot qua 4 ky tu!\n");
			continue;
		}
        if (findRoomIndex(newRoom.roomId) != -1) {
            printf("Thong bao Loi: Phong [%s] da ton tai!\n", newRoom.roomId);
        } else {
            break;
        }
    } while (true);

    do {
        printf("Nhap Loai phong (1: Don, 2: Doi): ");
        if (scanf("%d", &newRoom.type) != 1 || (newRoom.type != 1 && newRoom.type != 2)) {
            while (getchar() != '\n');
            printf("Thong bao Loi: Loai phong chi duoc chon 1 (Don) hoac 2 (Doi)!\n");
        } else {
            break;
        }
    } while (true);

    do {
        printf("Nhap Gia phong moi dem (> 0): ");
        if (scanf("%lf", &newRoom.price) != 1 || newRoom.price <= 0) {
            while (getchar() != '\n');
            printf("Thong bao Loi: Gia phong phai lon han 0!\n");
        } else {
            break;
        }
    } while (true);

    newRoom.status = 0;
    
    rooms[roomCount++] = newRoom;
    
    printf("\n--- Thanh cong ---\n");
    printf("Thong bao: Them phong thanh cong! Phong [%s] da duoc dat.\n", newRoom.roomId);
}

void F02_UpdateRoom() {
    printf("\n--- 2: Cap nhat phong ---\n");
    char id[5];
    printf("Nhap So phong can cap nhat: ");
    scanf("%s", id);

    int index = findRoomIndex(id);
    if (index == -1) {
        printf("Thong bao Loi: Khong tim thay phong [%s]!\n", id);
        return;
    }

    Room *r = &rooms[index];
    int newType;
    double newPrice;

    do {
        printf("Nhap Loai phong moi (1: Don, 2: Doi, 0: Bo qua): ");
        if (scanf("%d", &newType) != 1 || (newType != 0 && newType != 1 && newType != 2)) {
            while (getchar() != '\n');
            printf("Thong bao Loi: Loai phong chi duoc chon 1 hoac 2!\n");
        } else {
            if (newType != 0) r->type = newType;
            break;
        }
    } while (true);
    
    do {
        printf("Nhap Gia phong moi (> 0 | 0: Bo qua): ");
        if (scanf("%lf", &newPrice) != 1 || (newPrice < 0)) {
            while (getchar() != '\n');
            printf("Thong bao Loi: Gia phong phai lon hon 0!\n");
        } else {
            if (newPrice > 0) r->price = newPrice;
            break;
        }
    } while (true);

    printf("\n--- Thanh cong ---\n");
    printf("Thong bao: Cap nhat thong tin phong [%s] thanh cong!\n", id);
    printf("Du lieu phong da duoc thay doi.\n");
}

void F03_LockRoom() {
    printf("\n--- 3: Bao tri phong (Khoa) ---\n");
    char id[5];
    printf("Nhap So phong can dua vao bao tri: ");
    scanf("%s", id);

    int index = findRoomIndex(id);
    if (index == -1) {
        printf("Thong bao Loi: Khong tim thay phong [%s]!\n", id);
        return;
    }

    if (rooms[index].status == 1) {
        printf("Thong bao Loi: Phong [%s] dang co khach, khong the dua vao bao tri!\n", id);
        return;
    }
    
    rooms[index].status = 2;

    printf("\n--- Thanh cong ---\n");
    printf("Thong bao: Da dua phong [%s] vao trang thai 'Bao tri' thanh cong!\n", id);
    printf("Du lieu duoc cap nhat thanh cong.\n");
}

void F04_DisplayRooms() {
    printf("\n--- 4: Hien thi danh sach phong ---\n");
    
    if (roomCount == 0) {
        printf("Thong bao: Danh sach phong hien tai trong! Vui long them phong truoc.\n");
        return;
    }

    int totalPages = (roomCount + PAGE_SIZE - 1) / PAGE_SIZE;
    int currentPage = 1;
    char input[10];

    do {
        printf("\n--- Trang %d/%d ---\n", currentPage, totalPages);
        printf("+------+---------+----------+-----------+---------------+\n");
        printf("| STT  | Phong   | Loai     | Gia/Dem   | Trang thai    |\n");
        printf("+------+---------+----------+-----------+---------------+\n");
        
        int start = (currentPage - 1) * PAGE_SIZE;
        int end = start + PAGE_SIZE;
        if (end > roomCount) end = roomCount;

        for (int i = start; i < end; i++) {
            printf("| %-4d | %-7s | %-8s | %-9.0f | %-13s |\n", 
                   i + 1, rooms[i].roomId, getTypeString(rooms[i].type), 
                   rooms[i].price, getStatusString(rooms[i].status));
        }
        printf("+------+---------+----------+-----------+---------------+\n");

        printf("So trang muon xem (1-%d) \n", totalPages);
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }
        input[strcspn(input, "\n")] = 0; 

        if (strlen(input) == 0) {
            if (currentPage < totalPages) { 
                currentPage++;
            } else {
                printf("Thong bao: Da hien thi het danh sach.\n");
                break;
            }
        } else if (sscanf(input, "%d", &currentPage) == 1) {
            if (currentPage < 1 || currentPage > totalPages) {
                printf("Loi: So trang khong hop le.\n");
                currentPage = (currentPage < 1) ? 1 : totalPages;
            }
        } else {
            printf("Loi: khong hop le. Vui long nhap so trang hoac Enter.\n");
            currentPage = (currentPage < 1) ? 1 : currentPage;
        }

    } while (true);
    printf("\nBam enter de hien menu.\n", PAGE_SIZE);
}

void F05_SearchAvailableRoomsByType() {
    printf("\n--- 5: Tim kiem (phong trong theo loai) ---\n");
    int type;
    int foundCount = 0;

    do {
        printf("Nhap Loai phong can tim (1: Don hoac 2: Doi): ");
        if (scanf("%d", &type) != 1 || (type != 1 && type != 2)) {
            while (getchar() != '\n');
            printf("Thong bao Loi: Vui long chon 1 (Don) hoac 2 (Doi)!\n");
        } else {
            break;
        }
    } while (true);
    
    while (getchar() != '\n');

    printf("\n--- Danh sach phong trong loai %s ---\n", getTypeString(type));
    printf("+------+---------+----------+-----------+\n");
    printf("| STT  | Phong   | Loai     | Gia/Dem   |\n");
    printf("+------+---------+----------+-----------+\n");
    
    for (int i = 0; i < roomCount; i++) {
        if (rooms[i].status == 0 && rooms[i].type == type) {
            printf("| %-4d | %-7s | %-8s | %-9.0f |\n", 
                   ++foundCount, rooms[i].roomId, getTypeString(rooms[i].type), 
                   rooms[i].price);
        }
    }
    printf("+------+---------+----------+-----------+\n");

    if (foundCount == 0) {
        printf("\nThong bao: Hien tai khong co phong trong loai %s!\n", getTypeString(type));
    } else {
        printf("\nHien thi Danh sach cac phong trong theo loai (dang bang).\n");
        printf("\nBam enter de hien menu.\n"); 
    }
}

void F06_SortRoomsByPrice() {
    printf("\n--- 6: Sap xep danh sach phong (theo gia phong) ---\n");
    
    if (roomCount == 0) {
        printf("Thông báo: Danh sach phong trong, khong can sap xep!\n");
        return;
    }

    Room tempRooms[MAX_ROOMS];
    memcpy(tempRooms, rooms, roomCount * sizeof(Room));
    
    qsort(tempRooms, roomCount, sizeof(Room), compareRoomsByPrice);
    
    printf("Thong bao: Da sap xep danh sach phong theo gia giam dan thanh cong!\n");
    printf("Tu dong hien thi lai danh sach duoc sap xep.\n");

    printf("\n--- Danh sach phong da sap xep (Gia Giam Dan) ---\n");
    printf("+------+---------+----------+-----------+---------------+\n");
    printf("| STT  | Phong   | Loai     | Gia/Dem   | Trang thai    |\n");
    printf("+------+---------+----------+-----------+---------------+\n");
    for (int i = 0; i < roomCount; i++) {
        printf("| %-4d | %-7s | %-8s | %-9.0f | %-13s |\n", 
               i + 1, tempRooms[i].roomId, getTypeString(tempRooms[i].type), 
               tempRooms[i].price, getStatusString(tempRooms[i].status));
    }
    printf("+------+---------+----------+-----------+---------------+\n");
}

void F07_CheckIn() {
    if (bookingCount >= MAX_BOOKINGS) {
        printf("Loi: Da dat gioi han so luong giao dich (%d).\n", MAX_BOOKINGS);
        return;
    }

    printf("\n--- 7: Check-in (Giao dich nhan phong) ---\n");
    char id[5];
    char name[50];
    int days;
    int index = -1;

    do {
        printf("Nhap So Phong: ");
        scanf("%s", id);
        index = findRoomIndex(id);
        
        if (index == -1) {
            printf("Thong bao Loi: Khong tim thay phong [%s]!\n", id);
            return;
        }

        if (rooms[index].status == 1) {
            printf("Thong bao Loi: Phong [%s] dang co khach!\n", id);
            return;
        }
        if (rooms[index].status == 2) {
            printf("Thong bao Loi: Phong [%s] dang bao tri!\n", id);
            return;
        }
        break;
    } while (true);
    
    printf("Nhap Ten khach hang: ");
    scanf(" %[^\n]", name);
    do {
        printf("Nhap So ngay o (days, > 0): ");
        if (scanf("%d", &days) != 1 || days <= 0) {
            while (getchar() != '\n');
            printf("Thong bao loi: So ngay o phai lon hon 0!\n");
        } else {
            break;
        }
    } while (true);
    
    Room *r = &rooms[index];
    
    r->status = 1;
    
    Booking newBooking;
    generateBookingId(newBooking.bookId);
    strcpy(newBooking.roomId, id);
    strcpy(newBooking.customerName, name);
    newBooking.days = days;
    newBooking.totalCost = r->price * days;
    bookings[bookingCount++] = newBooking;

    printf("\n--- Thanh cong ---\n");
    printf("Thong bao: Check-in thanh cong! Ma dat phong: [%s]\n", newBooking.bookId);
    printf("In hoa don chi tiet:\n");
    printf("  Phong: %s\n", newBooking.roomId);
    printf("  Khach: %s\n", newBooking.customerName);
    printf("  So ngay: %d\n", newBooking.days);
    printf("  Tong tien: %.0f (Gia/Dem: %.0f * %d ngay)\n", newBooking.totalCost, r->price, newBooking.days);
}

void F08_ViewBookingHistory() {
    printf("\n--- 8: Lich su thue phong ---\n");
    char id[5];
    printf("Nhap So phong can xem lich su: ");
    scanf("%s", id);
    
    int roomIdx = findRoomIndex(id);
    if (roomIdx == -1) {
        printf("Thong bao Loi: Khong tim thay phong [%s]!\n", id);
        return;
    }

    int historyCount = 0;
    
    printf("\n--- Lich su thue phong [%s] (Loai: %s, Gia: %.0f) ---\n", 
           id, getTypeString(rooms[roomIdx].type), rooms[roomIdx].price);
    printf("+------+------------+----------------------------------+----------+------------+\n");
    printf("| STT  | Ma Booking | Ten Khach hang                   | So ngay o| Tong tien  |\n");
    printf("+------+------------+----------------------------------+----------+------------+\n");
    
    for (int i = 0; i < bookingCount; i++) {
        if (strcmp(bookings[i].roomId, id) == 0) {
            printf("| %-4d | %-10s | %-32s | %-8d | %-10.0f |\n", 
                   ++historyCount, bookings[i].bookId, bookings[i].customerName, 
                   bookings[i].days, bookings[i].totalCost);
        }
    }
    printf("+------+------------+----------------------------------+----------+------------+\n");

    if (historyCount == 0) {
        printf("Thông báo: Phong [%s] chua tung co khach thue!\n", id);
    } else {
        printf("\nDa hien thi bang lich su chi tiet (%d giao dich).\n", historyCount);
    }
}

void displayMenu() {
    printf("\n+==============================================+\n");
    printf("|      MENU HE THONG QUAN LY MINI HOTEL        |\n");
    printf("+==============================================+\n");
    printf("| 1. Them phong moi                            |\n");
    printf("|----------------------------------------------|\n");
    printf("| 2. Cap nhat phong                            |\n");
    printf("|----------------------------------------------|\n"); 
    printf("| 3. Bao tri phong (Khoa)                      |\n");
    printf("|----------------------------------------------|\n"); 
    printf("| 4. Hien thi danh sach                        |\n");
    printf("|----------------------------------------------|\n"); 
    printf("| 5. Tim kiem                                  |\n");
    printf("|----------------------------------------------|\n"); 
    printf("| 6. Sap xep danh sach phong (Theo gia phong)  |\n");
    printf("|----------------------------------------------|\n"); 
    printf("| 7. Check-in (Giao dich)                      |\n");
    printf("|----------------------------------------------|\n"); 
    printf("| 8. Lich su thue                              |\n");
    printf("|----------------------------------------------|\n");
    printf("| 0. Thoat                                     |\n"); 
    printf("|----------------------------------------------|\n");
    printf("Nhap lua chon cua ban: ");
}

void initializeData() {

    strcpy(rooms[roomCount].roomId, "101"); rooms[roomCount].type = 1; rooms[roomCount].price = 500; rooms[roomCount++].status = 0;
    strcpy(rooms[roomCount].roomId, "102"); rooms[roomCount].type = 2; rooms[roomCount].price = 1800; rooms[roomCount++].status = 1;
    strcpy(rooms[roomCount].roomId, "201"); rooms[roomCount].type = 1; rooms[roomCount].price = 550; rooms[roomCount++].status = 0;
    strcpy(rooms[roomCount].roomId, "202"); rooms[roomCount].type = 2; rooms[roomCount].price = 900; rooms[roomCount++].status = 2;
    strcpy(rooms[roomCount].roomId, "301"); rooms[roomCount].type = 2; rooms[roomCount].price = 1500; rooms[roomCount++].status = 0;
    strcpy(rooms[roomCount].roomId, "302"); rooms[roomCount].type = 1; rooms[roomCount].price = 500; rooms[roomCount++].status = 0;
    strcpy(rooms[roomCount].roomId, "401"); rooms[roomCount].type = 2; rooms[roomCount].price = 1800; rooms[roomCount++].status = 1;
    strcpy(rooms[roomCount].roomId, "402"); rooms[roomCount].type = 1; rooms[roomCount].price = 5000; rooms[roomCount++].status = 0;
   
    strcpy(bookings[bookingCount].bookId, "B100000"); strcpy(bookings[bookingCount].roomId, "102");
    strcpy(bookings[bookingCount].customerName, "Ronaldo"); bookings[bookingCount].days = 3;
    bookings[bookingCount++].totalCost = 1800 * 3;
    
    strcpy(bookings[bookingCount].bookId, "B100001"); strcpy(bookings[bookingCount].roomId, "102");
    strcpy(bookings[bookingCount].customerName, "Bang Xe B"); bookings[bookingCount].days = 1;
    bookings[bookingCount++].totalCost = 1800 * 1;
    
    nextBookingId += 2;

    printf("Da khoi dong he thong (Bam enter de hien menu).\n", roomCount, bookingCount);
}

int main() {

    initializeData();

    int choice;
    do {
        while (getchar() != '\n'); 
        
        displayMenu();
        if (scanf("%d", &choice) != 1) {
            choice = -1;
        }

        switch (choice) {
            case 1: F01_CreateNewRoom(); break;
            case 2: F02_UpdateRoom(); break;
            case 3: F03_LockRoom(); break;
            case 4: F04_DisplayRooms(); break;
            case 5: F05_SearchAvailableRoomsByType(); break;
            case 6: F06_SortRoomsByPrice(); break;
            case 7: F07_CheckIn(); break;
            case 8: F08_ViewBookingHistory(); break;
            case 0: 
                printf("\nDa thoat chuong trinh. Tam biet (>.<)!\n");
                break;
            default:
                printf("\nLua chon khong hop le. Vui long chon lai (0-8).\n");
                break;
        }
    } while (choice != 0);

    return 0;
}

