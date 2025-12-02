#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define Max 100   
#include <string.h>

// cau truc du lieu 

// ==cau truc luu thong tin dia diem (diem di / diem den)==
struct Location {
    char name[50];      // ten diem 
    char address[100];  // dia diem chi tiet 
};

// ==cau truc luu thong tin hanh khach== 
struct Passenger {
    char name[50];   // ten hanh kach 
    char phone[15];  // so dien thoai 
};

//==cau truc luu thong tin chuyen xe==
struct Trip {
    char tripId[20];              // ma chuyen xe, duy nhat 
    struct Location departure;    // thong tin diem di 
    struct Location destination;  // thong in diem den 
    char date[20];                // ngay gio 
    int totalSeats;               // tong so ghe cua xe 
    int bookedSeats;              // so ghe da dat 
};

// cau truc luu thong 
struct Ticket {
    char ticketId[20];           // ma ve 
    char tripId[20];             // ma chuyen xe lien ket 
    struct Passenger passenger;  // thong tin hanh khach 
    int seatNumber;              // so ghe duoc cap 
    double price;                // gia ve 
    int paymentStatus;           // trang thai thanh toan 
    char date[20];               // ngay dat ve 
};

//==khai bao ham==
void trim(char *str);
void inputString(const char *label, char *str, int size);   // Ham nhap chuoi
int inputInt(const char *label);                            // Ham nhap so nguyen
int validateTrip(struct Trip *trip);                        // Kiem tra thong tin chuyen xe

void printMenu();                                            // In menu
int isLeapYear(int year);                                    // Kiem tra nam nhuan
int isValidDate(int d, int m, int y);                        // Kiem tra ngay hop le
void parseDate(char *input, char *output);                   // Chuyen dinh dang ngay sang ddmmyyyy
void createNewTrip(struct Trip trips[], int *a);             // Tao chuyen xe moi
void updateTripInfo(struct Trip trips[], int a);             // Cap nhat thong tin chuyen xe
void bookTicket(struct Trip trips[], int a, struct Ticket tickets[], int *t);        // Dat ve
void checkTicketStatus(struct Ticket tickets[], int t);                              // Kiem tra trang thai ve
void listTrips(struct Trip trips[], int a);                                          // Liet ke danh sach chuyen
void payTicket(struct Ticket tickets[], int t);                                      // Thanh toan ve
void manageTicketStatus(struct Ticket tickets[], int t, struct Trip trips[], int a); // Quan ly trang thai ve
void revenueReport(struct Ticket tickets[], int t, struct Trip trips[], int a);      // Bao cao doanh thu


// ========================== du lieu mau  ==========================
void initSampleTrips(struct Trip trips[], int *a) {
    struct Trip sample[] = {
        {"CX01", {"Ha Noi", "Ben Xe My Dinh"}, {"Hai Phong", "Ben Xe Niem Nghia"}, "12122025", 40, 10},
        {"CX02", {"Da Nang", "Trung Tam"}, {"Hue", "Ben Xe Phia Nam"}, "14122025", 30, 5},
        {"CX03", {"Sai Gon", "Ben Xe Mien Dong"}, {"Vung Tau", "Ben Xe Vung Tau"}, "15122025", 45, 20},
        {"CX04", {"Ha Noi", "Giap Bat"}, {"Nam Dinh", "Ben Xe Nam Dinh"}, "18122025", 50, 12},
        {"CX05", {"Can Tho", "Ben Xe Can Tho"}, {"Sai Gon", "Mien Tay"}, "20122025", 38, 9},
        {"CX06", {"Quang Ngai", "TP Quang Ngai"}, {"Da Nang", "Ben Xe Da Nang"}, "22122025", 42, 17},
        {"CX07", {"Nha Trang", "Ben Xe Nha Trang"}, {"Da Lat", "Ben Xe Phia Nam"}, "24122025", 32, 8},
        {"CX08", {"Phu Yen", "Tuy Hoa"}, {"Gia Lai", "Pleiku"}, "26122025", 36, 6}
    };

    int n = sizeof(sample) / sizeof(sample[0]);
    for (int i = 0; i < n; i++) {
        trips[i] = sample[i];
    }

    *a = n;
}
// ========================== MAIN ==========================

int main() {
    struct Trip trips[Max];     
    struct Ticket tickets[Max]; 

    int a = 0;  
    int t = 0; 

    initSampleTrips(trips, &a);  

    int choice;
    char ch;

    do {
        printMenu();
        printf("Nhap lua chon cua ban: ");

        ch = getchar();
        if (ch == '\n') {
            printf(">> Khong duoc nhan Enter rong!\n");
            continue;
        }

        ungetc(ch, stdin);

        if (scanf("%d", &choice) != 1) {
            while ((ch = getchar()) != '\n' && ch != EOF);
            printf("Lua chon khong hop le! Nhap lai.\n");
            continue;
        }

        while ((ch = getchar()) != '\n' && ch != EOF);

        switch (choice) {
            case 1: createNewTrip(trips, &a); break;
            case 2: updateTripInfo(trips, a); break;
            case 3: bookTicket(trips, a, tickets, &t); break;
            case 4: checkTicketStatus(tickets, t); break;
            case 5: listTrips(trips, a); break;        
            case 6: payTicket(tickets, t); break; 
            case 7: manageTicketStatus(tickets, t, trips, a);   break;
            case 8: revenueReport(tickets, t, trips, a); break;
            case 9: printf("Thoat chuong trinh.\n"); break;
            default: printf("Lua chon khong hop le!\n");
        }

    } while (choice != 9);

    return 0;
}

// ham kiem tra nam nhuan
int isLeapYear(int year) {
    return (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
}


// ham kiem tra ngay hop le
int isValidDate(int d, int m, int y) {

    if (y < 1 || m < 1 || m > 12 || d < 1)
        return 0;

    int daysInMonth[] = { 0,31,28,31,30,31,30,31,31,30,31,30,31 };

    if (m == 2 && isLeapYear(y))
        daysInMonth[2] = 29;

    if (d > daysInMonth[m])
        return 0;

    return 1;
}

// ham chuyen dinh dang ngay sang ddmmyyyy
void parseDate(char *input, char *output) {
    int d, m, y;

    if (sscanf(input, "%d %d %d", &d, &m, &y) != 3) {
        strcpy(output, "00000000");
        return;
    }

    if (!isValidDate(d, m, y)) {
        strcpy(output, "00000000");
        return;
    }

    sprintf(output, "%02d%02d%04d", d, m, y);
}


void trim(char *str) {
    int len = strlen(str);

    
    while (len > 0 && str[len - 1] == ' ') {
        str[len - 1] = '\0';
        len--;
    }

    
    int start = 0;
    while (str[start] == ' ') {
        start++;
    }

    if (start > 0)
        memmove(str, str + start, strlen(str + start) + 1);  
}


// ==ham nhap kiem tra rong== 
void inputString(const char *label, char *str, int size) {
    do {
        printf("%s", label);
        fgets(str, size, stdin);
        str[strcspn(str, "\n")] = '\0';
               
        trim(str);
        

        if (strlen(str) == 0)
            printf(">> Khong duoc de rong! Vui long nhap lai.\n");

    } while (strlen(str) == 0);
}


//==ham so nguyen co kiem tra hop le==
int inputInt(const char *label) {
    char buf[50];
    int value;

    while (1) {
        printf("%s", label);
        fgets(buf, sizeof(buf), stdin);
        buf[strcspn(buf, "\n")] = '\0';

        if (strlen(buf) == 0) {
            printf(">> Khong duoc de rong!\n");
            continue;
        }

        if (sscanf(buf, "%d", &value) == 1)
            return value;

        printf(">> Vui long nhap so hop le!\n");
    }
}


// ==ham kiem tra thong tin chuyen xe hop le==
int validateTrip(struct Trip *trip) {
    if (strlen(trip->tripId) == 0 ||
        strlen(trip->departure.name) == 0 ||
        strlen(trip->departure.address) == 0 ||
        strlen(trip->destination.name) == 0 ||
        strlen(trip->destination.address) == 0 ||
        strlen(trip->date) == 0 ||
        trip->totalSeats <= 0) {

        return 0;
    }
    return 1;
}


// ========================== MENU ==========================
void printMenu() {
    printf("+------------------MENU------------------+\n");
    printf("|%-40s|\n","1. Them chuyen xe moi.");
    printf("|%-40s|\n","2. Cap nhap thong tin chuyen xe.");
    printf("|%-40s|\n","3. Dat ve.");
    printf("|%-40s|\n","4. Kiem tra tinh trang ve.");
    printf("|%-40s|\n","5. Liet ke chuyen xe.");
    printf("|%-40s|\n","6. Thanh toan ve.");
    printf("|%-40s|\n","7. Quan ly trang thai ve.");
    printf("|%-40s|\n","8. Bao cao doanh thu va thong ke ve.");
    printf("|%-40s|\n","9. Thoat chuong trinh.");
    printf("+----------------------------------------+\n");
}



// f01 Them chuyen xe moi
void createNewTrip(struct Trip trips[], int *a) {
    if (*a >= Max) {
        printf("Danh sach chuyen xe da day! Them that bai!\n");
        return;
    }

    struct Trip newTrip;

    inputString("Nhap ma chuyen xe: ", newTrip.tripId, sizeof(newTrip.tripId));

    for (int i = 0; i < *a; i++) {
        if (strcmp(trips[i].tripId, newTrip.tripId) == 0) {
            printf("Ma chuyen xe da ton tai! Them that bai.\n");
            return;
        }
    }

    inputString("Nhap ten diem di: ", newTrip.departure.name, sizeof(newTrip.departure.name));
    inputString("Nhap dia chi diem di: ", newTrip.departure.address, sizeof(newTrip.departure.address));

    inputString("Nhap ten diem den: ", newTrip.destination.name, sizeof(newTrip.destination.name));
    inputString("Nhap dia chi diem den: ", newTrip.destination.address, sizeof(newTrip.destination.address));

    char tempDate[50];
    do {
    inputString("Nhap ngay gio chuyen (d m yyyy): ", tempDate, sizeof(tempDate));
    parseDate(tempDate, newTrip.date);

    if (strcmp(newTrip.date, "00000000") == 0)
        printf(">> Vui long nhap lai ngay hop le!\n");

    } while (strcmp(newTrip.date, "00000000") == 0);



    newTrip.totalSeats = inputInt("Nhap tong so ghe: ");
    newTrip.bookedSeats = 0;

    if (!validateTrip(&newTrip)) {
        printf("Du lieu khong hop le. Them that bai!\n");
        return;
    }

    trips[*a] = newTrip;
    (*a)++;

    printf("Them chuyen xe thanh cong!\n");
}



// f02 Cap nhap thong tin chuyen xe
void updateTripInfo(struct Trip trips[], int a) {
    if (a == 0) {
        printf("Danh sach chuyen xe trong!\n");
        return;
    }

    char tripId[20];
    inputString("Nhap ma chuyen xe can cap nhat: ", tripId, sizeof(tripId));

    for (int i = 0; i < a; i++) {
        if (strcmp(trips[i].tripId, tripId) == 0) {

            struct Trip *t = &trips[i];

            printf("Nhap thong tin moi cho chuyen xe:\n");

            inputString("Nhap ma chuyen xe: ", t->tripId, sizeof(t->tripId));
            inputString("Nhap ten diem di: ", t->departure.name, sizeof(t->departure.name));
            inputString("Nhap dia chi diem di: ", t->departure.address, sizeof(t->departure.address));

            inputString("Nhap ten diem den: ", t->destination.name, sizeof(t->destination.name));
            inputString("Nhap dia chi diem den: ", t->destination.address, sizeof(t->destination.address));

            int newSeats;
            do {
                newSeats = inputInt("Nhap tong so ghe moi: ");
                if (newSeats < t->bookedSeats)
                    printf("Tong ghe >= so ghe da dat (%d). Nhap lai.\n", t->bookedSeats);
            } while (newSeats < t->bookedSeats);

            t->totalSeats = newSeats;

            char tempDate[50];
            do {
                inputString("Ngay dat (d m yyyy): ", tempDate, sizeof(tempDate));
                parseDate(tempDate, t->date);

                if (strcmp(t->date, "00000000") == 0)
                    printf(">> Ngay khong hop le! Nhap lai.\n");

            } while (strcmp(t->date, "00000000") == 0);



            printf("Cap nhat thong tin chuyen xe thanh cong!\n");
            return;
        }
    }

    printf("Khong tim thay chuyen xe voi ma %s\n", tripId);
}



// f03 Dat ve 
void bookTicket(struct Trip trips[], int numTrips, struct Ticket tickets[], int *numTickets) {

    if (numTrips == 0) {
        printf("Chua co chuyen xe nao!\n");
        return;
    }

    if (*numTickets >= Max) {
        printf("Danh sach ve da day!\n");
        return;
    }

    char tripId[20];

    inputString("Nhap ma chuyen xe muon dat ve: ", tripId, sizeof(tripId));

    int idx = -1;

    for (int i = 0; i < numTrips; i++) {
        if (strcmp(trips[i].tripId, tripId) == 0) {
            idx = i;
            break;
        }
    }


    if (idx == -1) {
        printf("Khong tim thay chuyen xe!\n");
        return;
    }


    if (trips[idx].bookedSeats >= trips[idx].totalSeats) {
        printf("Chuyen xe da het ghe!\n");
        return;
    }

    struct Ticket newTicket;
    sprintf(newTicket.ticketId, "VE%03d", *numTickets + 1); 
    strcpy(newTicket.tripId, tripId);

    printf("Nhap thong tin hanh khach:\n");
    inputString("Ten hanh khach: ", newTicket.passenger.name, sizeof(newTicket.passenger.name));
    inputString("So dien thoai: ", newTicket.passenger.phone, sizeof(newTicket.passenger.phone));

    newTicket.seatNumber = trips[idx].bookedSeats + 1;
    newTicket.price = 360000; 
    newTicket.paymentStatus = 0; 

    char tempDate[50];

    do {
        inputString("Nhap ngay dat ve (d m yyyy): ", tempDate, sizeof(tempDate));
        parseDate(tempDate, newTicket.date);

     if (strcmp(newTicket.date, "00000000") == 0)
        printf(">> Ngay dat ve khong hop le!\n");

    } while (strcmp(newTicket.date, "00000000") == 0);




    tickets[*numTickets] = newTicket;
    (*numTickets)++;

    trips[idx].bookedSeats++;

    printf("Dat ve thanh cong! Ma ve: %s - Ghe: %d\n", newTicket.ticketId, newTicket.seatNumber);
}



// f04 Kiem tra tinh trang ve
void checkTicketStatus(struct Ticket tickets[], int t) {
    if (t == 0) {
        printf("Chua co ve nao!\n");
        return;
    }

    char ticketId[20];
    inputString("Nhap ma ve can kiem tra: ", ticketId, sizeof(ticketId));

    for (int i = 0; i < t; i++) {
        if (strcmp(tickets[i].ticketId, ticketId) == 0) {

            printf("\n=== THONG TIN VE ===\n");
            printf("Ma ve: %s\n", tickets[i].ticketId);
            printf("Ma chuyen: %s\n", tickets[i].tripId);
            printf("Hanh khach: %s\n", tickets[i].passenger.name);
            printf("SDT: %s\n", tickets[i].passenger.phone);
            printf("So ghe: %d\n", tickets[i].seatNumber);
            printf("Gia ve: %.2f\n", tickets[i].price);
            printf("Trang thai thanh toan: %s\n", tickets[i].paymentStatus ? "Da thanh toan" : "Chua thanh toan");
            printf("Ngay dat: %s\n\n", tickets[i].date);
            return;
        }
    }

    printf("Khong tim thay ma ve!\n");
}

//f05 liet ke chuyen xe 

void listTrips(struct Trip trips[], int a) {
    if (a == 0) {
        printf("Chua co chuyen xe nao!\n");
        return;
    }

    for (int i = 0; i < a; i++) {
        if (strlen(trips[i].tripId) == 0 ||
            strlen(trips[i].departure.name) == 0 ||
            strlen(trips[i].departure.address) == 0 ||
            strlen(trips[i].destination.name) == 0 ||
            strlen(trips[i].destination.address) == 0 ||
            strlen(trips[i].date) == 0 ||
            trips[i].totalSeats <= 0) {
            
            printf("Chuyen xe thu %d co thong tin chua day du.\n", i + 1);
            printf("Vui long nhap lai thong tin truoc khi liet ke.\n");
            return;
        }
    }

    int pageSize = 4;
    int totalPages = (a + pageSize - 1) / pageSize;
    int page = 1;
    char cmd[10];

    while (1) {
        system("cls");
        printf("\n============= DANH SACH CHUYEN XE (Trang %d/%d) =============\n", page, totalPages);
        printf("+----------+------------+----------------------+----------------------+------------+------------+\n");
        printf("| %-8s | %-10s | %-20s | %-20s | %-10s | %-10s |\n", "Ma", "Ngay", "Diem di", "Diem den", "Tong ghe", "Da dat");
        printf("+----------+------------+----------------------+----------------------+------------+------------+\n");

        int start = (page - 1) * pageSize;
        int end = start + pageSize;
        if (end > a) end = a;

        for (int i = start; i < end; i++) {
            printf("| %-8s | %-10s | %-20s | %-20s | %-10d | %-10d |\n",
                trips[i].tripId,
                trips[i].date,
                trips[i].departure.name,
                trips[i].destination.name,
                trips[i].totalSeats,
                trips[i].bookedSeats
            );
        }

        printf("+----------+------------+----------------------+----------------------+------------+------------+\n");

        do {
            printf("Nhan (N) trang sau | (P) trang truoc | (Q) thoat: ");
            fgets(cmd, sizeof(cmd), stdin);
            cmd[strcspn(cmd, "\n")] = '\0';

            if (strlen(cmd) == 0) {
                printf("Vui long nhap lai!\n");
            }
        } while (strlen(cmd) == 0);

        if (cmd[0] == 'N' || cmd[0] == 'n') {
            if (page < totalPages) page++;
        } else if (cmd[0] == 'P' || cmd[0] == 'p') {
            if (page > 1) page--;
        } else if (cmd[0] == 'Q' || cmd[0] == 'q') {
            break;
        } else {
            printf("Lua chon khong hop le! Nhan phim bat ky de tiep tuc...");
            getchar();
        }
    }
}


// f06 Thanh toan ve
void payTicket(struct Ticket tickets[], int t) {

    if (t == 0) {
        printf("Khong co ve de thanh toan!\n");
        return;
    }

    char ticketId[20];
    inputString("Nhap ma ve can thanh toan: ", ticketId, sizeof(ticketId));

    int ticketIndex = -1;

    for (int i = 0; i < t; i++) {
        if (strcmp(tickets[i].ticketId, ticketId) == 0) {
            ticketIndex = i;
            break;
        }
    }

    if (ticketIndex == -1) {
        printf("Ma ve khong ton tai!\n");
        return;
    }

    struct Ticket *tk = &tickets[ticketIndex];



    if (tk->paymentStatus == 1) {
        printf(">> VE DA THANH TOAN TRUOC DO. KHONG THE THANH TOAN LAI!\n");
        return;
    }

    if (tk->paymentStatus == 2) {
        printf(">> VE DA BI HUY! KHONG THE THANH TOAN VE DA HUY!\n");
        return;
    }

    if (tk->paymentStatus == 3) {
        printf(">> VE DANG BI KHOA! KHONG THE THANH TOAN KHI VE DANG KHOA!\n");
        return;
    }


    tk->paymentStatus = 1;

    printf("\n=== THANH TOAN VE THANH CONG ===\n");
    printf("Ma ve       : %s\n", tk->ticketId);
    printf("Ma chuyen   : %s\n", tk->tripId);
    printf("So ghe      : %d\n", tk->seatNumber);
    printf("Gia ve      : %.0f VND\n", tk->price);
    printf("Trang thai  : DA THANH TOAN\n\n");
}



// f07 - Quan ly trang thai ve
void manageTicketStatus(struct Ticket tickets[], int t, struct Trip trips[], int a) {

    if (t == 0) {
        printf("Chua co ve nao trong he thong!\n");
        return;
    }

    printf("\n===== QUAN LY TRANG THAI VE =====\n");
    printf("1. Kiem tra trang thai ve\n");
    printf("2. Huy ve\n");
    printf("3. Khoa ve\n");
    printf("4. Thoat\n");

    int choose = inputInt("Nhap lua chon: ");
    if (choose == 4) return;

    char ticketId[20];
    inputString("Nhap ma ve: ", ticketId, sizeof(ticketId));

    
    int ticketIndex = -1;
    for (int i = 0; i < t; i++) {
        if (strcmp(tickets[i].ticketId, ticketId) == 0) {
            ticketIndex = i;
            break;
        }
    }

    if (ticketIndex == -1) {
        printf(">> Ma ve khong ton tai!\n");
        return;
    }

    struct Ticket *tk = &tickets[ticketIndex];

    // ===== TIM CHUYEN XE =====
    int tripIndex = -1;
    for (int i = 0; i < a; i++) {
        if (strcmp(trips[i].tripId, tk->tripId) == 0) {
            tripIndex = i;
            break;
        }
    }

    if (tripIndex == -1) {
        printf(">> Loi: Khong tim thay chuyen xe!\n");
        return;
    }

    struct Trip *tr = &trips[tripIndex];

    
  if (choose == 1) {

    printf("\n===== TRANG THAI VE =====\n");
    printf("Ma ve: %s\n", tk->ticketId);
    printf("Ma chuyen: %s\n", tk->tripId);

    
    if (tk->paymentStatus == 0)
        printf("Trang thai: Chua thanh toan\n");
    else if (tk->paymentStatus == 1)
        printf("Trang thai: Da thanh toan\n");
    else if (tk->paymentStatus == 2)
        printf("Trang thai: Da HUY\n");
    else if (tk->paymentStatus == 3)
        printf("Trang thai: Da KHOA\n");


    if (tk->paymentStatus == 2)
        printf("Tinh trang huy: Da huy\n");
    else
        printf("Tinh trang huy: Chua huy\n");

    if (tk->paymentStatus == 3)
        printf("Tinh trang khoa: Da khoa\n");
    else
        printf("Tinh trang khoa: Chua khoa\n");

    return;
}

    
    if (choose == 2) {

        printf("\n===== HUY VE =====\n");

        if (tk->paymentStatus == 1) {
            printf(">> KHONG THE HUY VE DA THANH TOAN!\n");
            return;
        }
        if (tk->paymentStatus == 2) {
            printf(">> Ve da HUY truoc do!\n");
            return;
        }
        if (tk->paymentStatus == 3) {
            printf(">> Ve dang bi KHOA, khong the HUY!\n");
            return;
        }

        if (tr->bookedSeats > 0)
            tr->bookedSeats--;

        tk->paymentStatus = 2;
        printf(">>> HUY VE THANH CONG!\n");
        return;
    }

    
    if (choose == 3) {

        printf("\n===== KHOA VE =====\n");

        if (tk->paymentStatus == 1) {
            printf(">> KHONG THE KHOA VE DA THANH TOAN!\n");
            return;
        }
        if (tk->paymentStatus == 2) {
            printf(">> Ve da HUY, khong the KHOA!\n");
            return;
        }
        if (tk->paymentStatus == 3) {
            printf(">> Ve da bi KHOA truoc do!\n");
            return;
        }

        tk->paymentStatus = 3;
        printf(">>> VE DA KHOA THANH CONG!\n");
        return;
    }

    printf("Lua chon khong hop le!\n");
}



// f08 - Bao cao doanh thu va thong ke
void revenueReport(struct Ticket tickets[], int t, struct Trip trips[], int a) {

    if (t == 0) {
        printf("Khong co ve nao trong he thong!\n");
        return;
    }

    int mode;
    printf("\n===== MENU BAO CAO =====\n");
    printf("1. Bao cao doanh thu he thong\n");
    printf("2. Bao cao theo ma chuyen xe\n");
    printf("3. Bao cao theo khoang thoi gian\n");
    mode = inputInt("Nhap lua chon: ");

    printf("\n===== BAO CAO DOANH THU =====\n");

    int totalTickets = 0;      
    int totalPaid = 0;         
    double totalRevenue = 0;   

    double totalAllSystem = 0; 

  
    for (int i = 0; i < t; i++) {
        if (tickets[i].paymentStatus == 1)
            totalAllSystem += tickets[i].price;
    }

    char tripId[20];
    char dateFrom[20], dateTo[20];


    if (mode == 1) {

        printf(">>> Bao cao doanh thu he thong\n\n");

        printf("%-10s %-10s %-15s %-10s %-10s\n",
               "MaVe", "MaCX", "NgayDat", "TT", "Gia");

        for (int i = 0; i < t; i++) {
            totalTickets++;

            printf("%-10s %-10s %-15s %-10s %-10.0f\n",
                   tickets[i].ticketId,
                   tickets[i].tripId,
                   tickets[i].date,
                   tickets[i].paymentStatus ? "PAID" : "UNPAID",
                   tickets[i].price
            );

            if (tickets[i].paymentStatus == 1) {
                totalPaid++;
                totalRevenue += tickets[i].price;
            }
        }

        printf("\n===== TONG KET =====\n");
        printf("Tong so ve: %d\n", totalTickets);
        printf("So ve da thanh toan: %d\n", totalPaid);
        printf("Doanh thu hop le: %.0f VND\n", totalRevenue);
        printf("Tong doanh thu toan he thong: %.0f VND\n", totalAllSystem);
        return;
    }


else if (mode == 2) {

    printf("\n>>> Bao cao thong ke TAT CA cac chuyen xe\n\n");

    printf("----------------------------------------------------------------------------------\n");
    printf("%-12s %-12s %-15s %-10s %-15s %-15s\n",
           "TripID", "Tong ve", "Da thanh toan", "Huy", "Con hieu luc", "Doanh thu");
    printf("----------------------------------------------------------------------------------\n");

    for (int cx = 0; cx < a; cx++) {

        char *currentTrip = trips[cx].tripId;

        int totalTickets = 0;
        int paidTickets = 0;
        int cancelledTickets = 0;
        int activeTickets = 0;
        double revenue = 0;

        for (int i = 0; i < t; i++) {
            if (strcmp(tickets[i].tripId, currentTrip) == 0) {

                totalTickets++;

                if (tickets[i].paymentStatus == 1) {
                    paidTickets++;
                    revenue += tickets[i].price;
                }
                else if (tickets[i].paymentStatus == 2) {
                    cancelledTickets++;
                }
                else {
                    activeTickets++; 
                }
            }
        }

       
        printf("%-12s %-12d %-15d %-10d %-15d %-15.0f\n",
               currentTrip, totalTickets, paidTickets, cancelledTickets, activeTickets, revenue);
    }

    printf("----------------------------------------------------------------------------------\n");

    return;
}




else if (mode == 3) { 

    char tempFrom[50], tempTo[50];

    // Nhap ngay bat dau
    do {
        inputString("Nhap ngay bat dau (d m yyyy): ", tempFrom, sizeof(tempFrom));
        parseDate(tempFrom, dateFrom);

        if (strcmp(dateFrom, "00000000") == 0)
            printf(">> Ngay bat dau khong hop le!\n");

    } while (strcmp(dateFrom, "00000000") == 0);

    
    do {
        inputString("Nhap ngay ket thuc (d m yyyy): ", tempTo, sizeof(tempTo));
        parseDate(tempTo, dateTo);

        if (strcmp(dateTo, "00000000") == 0)
            printf(">> Ngay ket thuc khong hop le!\n");

    } while (strcmp(dateTo, "00000000") == 0);

   
    if (strcmp(dateFrom, dateTo) > 0) {
        printf(">> Ngay bat dau lon hon ngay ket thuc! Tu dong doi lai.\n");
        char temp[20];
        strcpy(temp, dateFrom);
        strcpy(dateFrom, dateTo);
        strcpy(dateTo, temp);
    }

    

    totalTickets = 0;
    totalPaid = 0;
    totalRevenue = 0;

    printf("\n>>> Bao cao tu %s den %s\n\n", dateFrom, dateTo);

    printf("%-10s %-10s %-15s %-10s %-10s\n",
           "MaVe", "MaCX", "NgayDat", "TT", "Gia");

    for (int i = 0; i < t; i++) {

        // SO SANH CHUOI ddmmyyyy OK 
        if (strcmp(tickets[i].date, dateFrom) >= 0 &&
            strcmp(tickets[i].date, dateTo)   <= 0) {

            totalTickets++;

            printf("%-10s %-10s %-15s %-10s %-10.0f\n",
                   tickets[i].ticketId,
                   tickets[i].tripId,
                   tickets[i].date,
                   tickets[i].paymentStatus ? "PAID" : "UNPAID",
                   tickets[i].price
            );

            if (tickets[i].paymentStatus == 1) {
                totalPaid++;
                totalRevenue += tickets[i].price;
            }
        }
    }

    if (totalTickets == 0) {
        printf(">> Khong co ve nao trong khoang thoi gian!\n");
        return;
    }

    printf("\n===== TONG KET =====\n");
    printf("Tong so ve: %d\n", totalTickets);
    printf("So ve da thanh toan: %d\n", totalPaid);
    printf("Doanh thu hop le: %.0f VND\n", totalRevenue);
    printf("Tong doanh thu toan he thong: %.0f VND\n", totalAllSystem);

    return;
    }

}


