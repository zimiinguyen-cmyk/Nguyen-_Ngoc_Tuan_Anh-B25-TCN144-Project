#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Location {
    char name[50];
    char address[100];
};

struct Trip {
    char tripId[20];
    struct Location departure;
    struct Location destination;
    char date[20];
    int totalSeats;
    int bookedSeats;
};

struct Passenger {
    char name[50];
    char phone[15];
};

struct Ticket {
    char ticketId[20];
    char tripId[20];
    struct Passenger passenger;
    int seatNumber;
    double price;
    int paymentStatus;
    int status;
};

struct Trip trips[100];
int tripCount = 0;

struct Ticket tickets[200];
int ticketCount = 0;

char* inputString(char *target, int size, const char *prompt, int optional) {
    char buffer[200];
    printf("%s", prompt);
    fgets(buffer, sizeof(buffer), stdin);

    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') buffer[len - 1] = '\0';

    if (strlen(buffer) == 0) {
        if (optional) return target;
        printf("Loi: Khong duoc bo trong!\n");
        return NULL;
    }

    strncpy(target, buffer, size);
    target[size - 1] = '\0';

    return target;
}

int initSampleData() {

    struct Trip t1 = {"TDD1", {"Ha Noi", "My Dinh"}, {"Hai Phong", "Niem Nghia"}, "01/1/2024 08:00", 40, 2};
    struct Trip t2 = {"TDD2", {"Ha Noi", "Giap Bat"}, {"Nam Dinh", "Nam Dinh"}, "01/12/2025 09:00", 30, 1};
    struct Trip t3 = {"CNTT3", {"Sai Gon", "Mien Dong"}, {"Vung Tau", "Vung Tau"}, "02/12/2025 07:30", 45, 1};
    struct Trip t4 = {"CNTT4", {"Da Nang", "Trung Tam"}, {"Hue", "Phia Nam"}, "03/12/2025 10:00", 50, 0};
    struct Trip t5 = {"CNTT5", {"Can Tho", "91B"}, {"Sai Gon", "Mien Tay"}, "04/12/2025 06:00", 60, 1};

    trips[tripCount++] = t1;
    trips[tripCount++] = t2;
    trips[tripCount++] = t3;
    trips[tripCount++] = t4;
    trips[tripCount++] = t5;

    struct Ticket k1 = {"V001", "TDD1", {"Xonne", "0901000001"}, 1, 150000, 1};
    struct Ticket k2 = {"V002", "TDD2", {"Sang", "0902000002"}, 2, 150000, 0};
    struct Ticket k3 = {"V003", "CNTT3", {"Shark", "0903000003"}, 1, 150000, 1};
    struct Ticket k4 = {"V004", "CNTT4", {"Haikai", "0904000004"}, 1, 150000, 0};
    struct Ticket k5 = {"V005", "CNTT5", {"Shi", "0905000005"}, 1, 150000, 1};

    tickets[ticketCount++] = k1;
    tickets[ticketCount++] = k2;
    tickets[ticketCount++] = k3;
    tickets[ticketCount++] = k4;
    tickets[ticketCount++] = k5;

    printf("Da tai du lieu mau (5 chuyen + 5 ve)\n");

    return 1;
}

int addTrip() {
    struct Trip t;

    if (inputString(t.tripId, 20, "Nhap ma chuyen xe: ", 0) == NULL) return 0;

    for (int i = 0; i < tripCount; i++) {
        if (strcmp(trips[i].tripId, t.tripId) == 0) {
            printf("Ma chuyen da ton tai!\n");
            return 0;
        }
    }

    if (inputString(t.departure.name, 50, "Diem di - ten: ", 0) == NULL) return 0;
    if (inputString(t.departure.address, 100, "Diem di - dia chi: ", 0) == NULL) return 0;
    if (inputString(t.destination.name, 50, "Diem den - ten: ", 0) == NULL) return 0;
    if (inputString(t.destination.address, 100, "Diem den - dia chi: ", 0) == NULL) return 0;
    if (inputString(t.date, 20, "Ngay gio: ", 0) == NULL) return 0;

    int total;
    printf("Tong so ghe: ");
    if (scanf("%d", &total) != 1 || total <= 0) {
        printf("Tong ghe phai > 0!\n");
        while (getchar() != '\n');
        return 0;
    }
    getchar();

    t.totalSeats = total;
    t.bookedSeats = 0;

    trips[tripCount++] = t;
    printf("Them chuyen thanh cong!\n");
    return 1;
}

int updateTrip() {
    char id[20];
    if (inputString(id, 20, "Nhap ma chuyen xe: ", 0) == NULL) return 0;

    int idx = -1;
    for (int i = 0; i < tripCount; i++)
        if (strcmp(trips[i].tripId, id) == 0) idx = i;

    if (idx == -1) {
        printf("Khong tim thay chuyen xe!\n");
        return 0;
    }

    if (inputString(trips[idx].departure.name, 50, "Diem di - ten: ", 0) == NULL) return 0;
    if (inputString(trips[idx].departure.address, 100, "Diem di - dia chi: ", 0) == NULL) return 0;
    if (inputString(trips[idx].destination.name, 50, "Diem den - ten: ", 0) == NULL) return 0;
    if (inputString(trips[idx].destination.address, 100, "Diem den - dia chi: ", 0) == NULL) return 0;
    if (inputString(trips[idx].date, 20, "Ngay gio: ", 0) == NULL) return 0;

    char temp[20];
    printf("Tong so ghe: ");
    fgets(temp, sizeof(temp), stdin);

    size_t len = strlen(temp);
    if (len > 0 && temp[len - 1] == '\n') temp[len - 1] = '\0';

    if (strlen(temp) == 0) {
        printf("Khong duoc bo trong!\n");
        return 0;
    }

    int newSeats = atoi(temp);

    if (newSeats < trips[idx].bookedSeats) {
        printf("So ghe moi < ghe da dat!\n");
        return 0;
    }

    trips[idx].totalSeats = newSeats;

    printf("Cap nhat thanh cong!\n");
    return 1;
}

int bookTicket() {
    char id[20];
    if (inputString(id, 20, "Nhap ma chuyen: ", 0) == NULL) return 0;

    int idx = -1;
    for (int i = 0; i < tripCount; i++)
        if (strcmp(trips[i].tripId, id) == 0) idx = i;

    if (idx == -1) {
        printf("Khong tim thay chuyen!\n");
        return 0;
    }

    if (trips[idx].bookedSeats >= trips[idx].totalSeats) {
        printf("Het ghe!\n");
        return 0;
    }

    if (inputString(tickets[ticketCount].ticketId, 20, "Nhap ma ve: ", 0) == NULL) return 0;

    strcpy(tickets[ticketCount].tripId, id);

    if (inputString(tickets[ticketCount].passenger.name, 50, "Ten HK: ", 0) == NULL) return 0;
    if (inputString(tickets[ticketCount].passenger.phone, 15, "SDT: ", 0) == NULL) return 0;

    tickets[ticketCount].seatNumber = trips[idx].bookedSeats + 1;
    tickets[ticketCount].price = 150000;
    tickets[ticketCount].paymentStatus = 0;

    ticketCount++;
    trips[idx].bookedSeats++;

    printf("Dat ve thanh cong!\n");
    return 1;
}

int checkTicket() {
    char id[20];
    if (inputString(id, 20, "Nhap ma ve: ", 0) == NULL) return 0;

    int tIndex = -1;
    for (int i = 0; i < ticketCount; i++) {
        if (strcmp(tickets[i].ticketId, id) == 0) {
            tIndex = i;
            break;
        }
    }

    if (tIndex == -1) {
        printf("Khong tim thay ve!\n");
        return 0;
    }

    int tripIndex = -1;
    for (int i = 0; i < tripCount; i++) {
        if (strcmp(trips[i].tripId, tickets[tIndex].tripId) == 0) {
            tripIndex = i;
            break;
        }
    }

    printf("\n=== VE XE ===\n");
    printf("Hanh khach: %s\n", tickets[tIndex].passenger.name);
    printf("SDT: %s\n", tickets[tIndex].passenger.phone);
    printf("Ghe: %d\n", tickets[tIndex].seatNumber);
    printf("Gia: %.2f\n", tickets[tIndex].price);

    printf("Trang thai: ");
    if (tickets[tIndex].paymentStatus == 1)
        printf("Da thanh toan\n");
    else
        printf("Chua thanh toan\n");

    if (tripIndex != -1) {
        printf("Chuyen: %s -> %s\n",
               trips[tripIndex].departure.name,
               trips[tripIndex].destination.name);
        printf("Ngay gio: %s\n", trips[tripIndex].date);
    }

    return 1;
}

int listTrips() {
    if (tripCount == 0) {
        printf("Chua co chuyen xe!\n");
        return 0;
    }

    printf("+----+-----------+---------------+---------------+---------------------+---------+\n");
    printf("| STT| Ma chuyen | Diem di       | Diem den      | Ngay gio            | Ghe     |\n");
    printf("+----+-----------+---------------+---------------+---------------------+---------+\n");

    for (int i = 0; i < tripCount; i++) {
        printf("| %-3d| %-9s | %-13s | %-13s | %-19s | %2d/%-3d |\n",
               i + 1,
               trips[i].tripId,
               trips[i].departure.name,
               trips[i].destination.name,
               trips[i].date,
               trips[i].bookedSeats,
               trips[i].totalSeats);
    }

    printf("+----+-----------+---------------+---------------+---------------------+---------+\n");

    return 1;
}

int payTicket() {
    char id[20];
    if (inputString(id, 20, "Nhap ma ve: ", 0) == NULL) return 0;

    int i;
    int found = 0;

    for (i = 0; i < ticketCount; i++) {
        if (strcmp(tickets[i].ticketId, id) == 0) {
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Khong tim thay ve!\n");
        return 0;
    }

    if (tickets[i].paymentStatus == 1) {
        printf("Ve da thanh toan truoc do!\n");
        return 0;
    }

    tickets[i].paymentStatus = 1;
    printf("Thanh toan thanh cong!\n");

    return 1;
}

int lockOrCancelTicket() {
    char id[20];
    char actionStr[10];
    int action;

    if (inputString(id, 20, "Nhap ticketId: ", 0) == NULL) return 0;
    if (inputString(actionStr, 10, "Nhap action (1 = Khoa, 2 = Huy): ", 0) == NULL) return 0;

    action = atoi(actionStr);
    if (action != 1 && action != 2) {
        printf("Action khong hop le!\n");
        return 0;
    }

    int tIndex = -1;
    for (int i = 0; i < ticketCount; i++) {
        if (strcmp(tickets[i].ticketId, id) == 0) {
            tIndex = i;
            break;
        }
    }

    if (tIndex == -1) {
        printf("Khong tim thay ve!\n");
        return 0;
    }

    if (tickets[tIndex].status == 1 || tickets[tIndex].status == 2) {
        printf("Ve da bi vo hieu hoa truoc do!\n");
        return 0;
    }

    if (action == 2) {
        if (tickets[tIndex].paymentStatus != 0) {
            printf("Khong the huy ve vi ve da thanh toan!\n");
            return 0;
        }

        int tripIndex = -1;
        for (int i = 0; i < tripCount; i++) {
            if (strcmp(trips[i].tripId, tickets[tIndex].tripId) == 0) {
                tripIndex = i;
                break;
            }
        }

        if (tripIndex != -1) trips[tripIndex].bookedSeats--;

        tickets[tIndex].status = 2;
        printf("Huy ve thanh cong!\n");
        return 1;
    }

    if (action == 1) {
        tickets[tIndex].status = 1;
        printf("Khoa ve thanh cong!\n");
        return 1;
    }

    return 0;
}

int generateRevenueReport() {
    double totalRevenue = 0;
    int paidTickets = 0;
    for (int i = 0; i < ticketCount; i++) {
        if (tickets[i].paymentStatus == 1) {
            totalRevenue += tickets[i].price;
            paidTickets++;
        }
    }
    printf("\nTong doanh thu: %.2f VND\n", totalRevenue);
    printf("So ve da thanh toan: %d\n", paidTickets);
    return 1;
}

int generateTripReport() {
    printf("\n=== Bao cao theo chuyen xe ===\n");
    printf("+--------+---------+------------+\n");
    printf("| TripId | Tong ve | Da TT      |\n");
    printf("+--------+---------+------------+\n");
    for (int i = 0; i < tripCount; i++) {
        int total = 0, paid = 0;
        for (int j = 0; j < ticketCount; j++) {
            if (strcmp(trips[i].tripId, tickets[j].tripId) == 0) {
                total++;
                if (tickets[j].paymentStatus == 1) paid++;
            }
        }
        if (total > 0)
            printf("| %-6s | %-7d | %-10d |\n", trips[i].tripId, total, paid);
    }
    printf("+--------+---------+------------+\n");
    return 1;
}

int generateTimeReport(const char* fromDate, const char* toDate) {
    if (strlen(fromDate) == 0 || strlen(toDate) == 0) {
        printf("Loi: Khong duoc bo trong!\n");
        return 0;
    }
    int totalTickets = ticketCount;
    double revenue = 0;
    for (int i = 0; i < ticketCount; i++)
        if (tickets[i].paymentStatus == 1) revenue += tickets[i].price;

    printf("\n=== Bao cao theo thoi gian ===\n");
    printf("Tu ngay: %s - Den ngay: %s\n", fromDate, toDate);
    printf("Tong ve: %d\n", totalTickets);
    printf("Tong doanh thu: %.2f VND\n", revenue);
    return 1;
}

int generateReport() {
    char type[10];
    char from[20] = "", to[20] = "";

    if (inputString(type, 10, "Chon loai bao cao (1=Tong DT, 2=Chuyen, 3=Thoi gian): ", 0) == NULL) {
        printf("Loi: Khong duoc bo trong!\n");
        return 0;
    }

    int t = atoi(type);

    if (t == 1) return generateRevenueReport();
    if (t == 2) return generateTripReport();
    if (t == 3) {
        if (inputString(from, 20, "Tu ngay: ", 0) == NULL ||
            inputString(to, 20, "Den ngay: ", 0) == NULL) {
            printf("Loi: Khong duoc bo trong!\n");
            return 0;
        }
        return generateTimeReport(from, to);
    }

    printf("Loai bao cao khong hop le!\n");
    return 0;
}

int main() {
    char input[10];
    int choice;

    int ok = initSampleData();
    if (!ok) {
        printf("Loi tai du lieu mau!\n");
    }

    while (1) {
        printf("\n=============== MENU ===============\n");
        printf("1. Them chuyen xe moi\n");
        printf("2. Cap nhat thong tin chuyen xe\n");
        printf("3. Dat ve\n");
        printf("4. Kiem tra ve\n");
        printf("5. Liet ke chuyen xe\n");
        printf("6. Thanh toan ve\n");
        printf("7. Quan ly trang thai ve (Khoa, Huy)\n");
        printf("8. Bao cao thong ke & doanh thu\n");
        printf("9. Thoat\n");
        printf("=====================================\n");
        printf("Chon: ");

        fgets(input, sizeof(input), stdin);
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') input[len - 1] = '\0';
        if (strlen(input) == 0) continue;

        choice = atoi(input);

        switch (choice) {
            case 1: 
			    addTrip(); 
				break;
            case 2: 
			    updateTrip(); 
				break;
            case 3:
			    bookTicket(); 
				break;
            case 4: 
			    checkTicket(); 
				break;
            case 5: 
			    listTrips(); 
				break;
            case 6: 
			    payTicket(); 
				break;
			case 7:
				lockOrCancelTicket();
				break;
			case 8:
				generateReport();
				break;
            case 9: 
			    return 0;
            default: printf("Lua chon khong hop le!\n");
        }
    }
}