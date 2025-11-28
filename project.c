#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_EMP 100
#define MAX_TS 1000
#define MAX 100
#define LINEBUF 200


typedef struct{
    char empId[20];
    char name[50];
    char position[30];
    double baseSalary;
    int workDay;
} Employee;

typedef struct {
    char logId[20];
    char empId[20];
    char date[20];
    char status[10];
} timeSheet;

Employee employees[MAX_EMP];
timeSheet timeSheets[MAX_TS];
int empCount = 0;
int tsCount = 0;


void removeNewline(char str[]){
    str[strcspn(str, "\n")] = '\0';
}

int readLine(char *buf, int size){
    if (fgets(buf, size, stdin) == NULL) return 0;
    removeNewline(buf);
    return 1;
}

int isEmpty(const char *s){
    return s[0] == '\0';
}

int isAlphaString(const char *s){
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] >= '0' && s[i] <= '9') return 0;
    }
    return 1;
}

int findEmployeeIndex(char* id){
    for (int i = 0; i < empCount; i++) {
        if (strcmp(employees[i].empId, id) == 0) {
            return i;
        }
    }
    return -1;
}


int tenNhap(char name[]){
    for (int i = 0; name[i] != '\0'; i++) {
        if (name[i] >= '0' && name[i] <= '9') {
            return 0; 
        }
    }
    return 1;
}

int daysInMonth(int month, int year){
    if (month < 1 || month > 12) return 0;

    int mdays[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (month == 2) {
        if (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0))
            return 29;
        return 28;
    }
    return mdays[month - 1];
}


void addEmployee(){
	
    if (empCount >= MAX_EMP) {
        printf("Danh sach day!\n");
        return;
    }
    Employee e;
    printf("\n|--------------------------|\n");
	printf("|--- THEM NHAN VIEN MOI ---|\n");
	printf("|--------------------------|\n");

    while (1) {
        printf("\nNhap ID: ");
        fflush(stdin);
        fgets(e.empId, 20, stdin);
        removeNewline(e.empId);
        if (strlen(e.empId) == 0){
        	printf("\n=> Khong duoc nhap Id rong.\n");
		continue;
		} 
        if (findEmployeeIndex(e.empId) != -1) {
            printf("\n=> ID da ton tai. Vui long nhap lai.\n");
        continue;
        } 
        break;
    }


	while(1){
    	printf("\nNhap ten: ");
    	fgets(e.name, 50, stdin);
    	removeNewline(e.name);
    if (strlen(e.name) == 0){
    	printf("\n=> Khong duoc nhap ten rong.\n");
    	continue;
	}
	if(!tenNhap(e.name)){
		printf("\n=> Yeu cau nhap dung ten.\n");
		continue;
	}
	break;
	}

    while(1){
    	printf("\nNhap chuc vu: ");
    	fgets(e.position, 15, stdin);
    	removeNewline(e.position);
    if (strlen(e.position) == 0){
    	printf("\n=> Khong duoc nhap chuc vu rong.\n");
    	continue;
	}
	if (!tenNhap(e.position)){
		printf("\n=> Yeu cau nhap dung chuc vu.\n");
		continue;
	}
	break;	
	}
	char temp[50];
    while(1){
    	printf("\nNhap luong co ban: ");
    	fflush(stdin);
    	fgets(temp, 50, stdin);
    	temp[strcspn(temp, "\n")] = 0;

    	if (strlen(temp) == 0) {
        	printf("\n=> Khong duoc nhap luong rong!\n");
        	continue;
    	}
    
   		 if (sscanf(temp, "%lf", &e.baseSalary) != 1 || e.baseSalary <= 0){
    		printf("\n=> Yeu cau nhap dung luong co ban.\n");
    		continue;
	}
	break;
}

    e.workDay = 0; 
    employees[empCount++] = e;
    printf("\n=> Them thanh cong. An Enter de mo menu.\n");
    getchar();
}



void updateEmployee(){
	if(empCount == 0){
		printf("\n=> Danh sach nhan vien rong. Khong the cap nhat.\n");
		return;	
	}
    char id[20];
    int idx;
	while(1){
	printf("\n|----------------------|\n");
	printf("|--- CAP NHAT HO SO ---|\n");
	printf("|----------------------|\n");
    printf("\nNhap ID nhan vien can sua: ");
    fflush(stdin);
    fgets(id, 20, stdin);
    removeNewline(id);
    idx = findEmployeeIndex(id);

	  if (idx == -1) {
        printf("\n=> Khong tim thay nhan vien!\n");
        continue;
    }
    break;
	}

	while(1){
    	printf("\nNhap chuc vu moi: ");
    	fgets(employees[idx].position, 15, stdin);
    	removeNewline(employees[idx].position);

    	if(strlen(employees[idx].position) == 0){
            printf("\n=> Khong duoc nhap rong!\n");
            continue;
    	}
    	break;
	}
	char tempSalary[50];
    while(1){
    	printf("\nNhap luong co ban moi: ");
    	fflush(stdin);
    	fgets(tempSalary, 50, stdin);
    	tempSalary[strcspn(tempSalary, "\n")] = 0;

    	if (strlen(tempSalary) == 0) {
        	printf("\n=> Khong duoc nhap rong!\n");
        	continue;
    	}
   		if (sscanf(tempSalary, "%lf", &employees[idx].baseSalary) != 1 || employees[idx].baseSalary <= 0){
    		printf("\n=> Yeu cau nhap dung luong moi.\n");
    		continue;
		}
	break;
	}
	printf("\n=> Cap nhat thanh cong. An Enter de mo menu\n");
	getchar();
}



void deleteEmployee(){
    if (empCount == 0){ 
		printf("Danh sach rong. Khong the xoa.\n"); 
			return; 
	}
			
    char buf[LINEBUF], id[20];
    printf("\n--- XOA NHAN VIEN (F03) ---\n");

    printf("Nhap ID can xoa: ");
    readLine(buf, sizeof(buf));
    
	if (isEmpty(buf)) { 
		printf("\n=> ID khong duoc rong.\n"); 
			return; 
	}
	
    strncpy(id, buf, sizeof(id)); id[sizeof(id)-1] = '\0';
    int idx = findEmployeeIndex(id);
    
	if (idx == -1) { 
		printf("\n=> Khong tim thay nhan vien.\n");
			 return; 
	}

    printf("\nBan co chac muon xoa %s (y/n)? ", employees[idx].name);
    readLine(buf, sizeof(buf));
	
	if (isEmpty(buf)){
		printf("\nHuy xoa (nhap rong).\n"); 
			return;
	}
    
	if (buf[0] == 'y' || buf[0] == 'Y') {
        for (int i = idx; i < empCount - 1; i++) employees[i] = employees[i+1];
        empCount--;
        printf("\n=> Xoa thanh cong. An Enter de mo menu.\n");
    } else {
        printf("\n=> Huy xoa. An Enter de mo menu.\n");
    }getchar();
    system("cls");
}



void printEmployee(){
    if (empCount == 0) {
        printf("\nDanh sach rong!\n");
        return;
    }


    int perPage = 3;  
    int totalPages = (empCount + perPage - 1) / perPage;
    int page = 1;
    char cmd[8];

    while (1) {
        int start = (page - 1) * perPage;
        int end = start + perPage;
        if (end > empCount) end = empCount;
		
		system("cls");
        printf("\n===== DANH SACH NHAN VIEN (Trang %d/%d) =====\n", page, totalPages);
        printf("|%-10s|%-25s|%-20s|%-12s|%-10s|\n", "ID", "Ten", "Chuc vu", "Luong CB", "Ngay cong");
        for (int i = 1; i <= 83; i++) {
			printf("-");
		}
			printf("\n");
        

        for (int i = start; i < end; i++) {
            printf("|%-10s|%-25s|%-20s|%-12.0f|%-10d|\n",
                   employees[i].empId,
                   employees[i].name,
                   employees[i].position,
                   employees[i].baseSalary,
                   employees[i].workDay);
                   for (int i = 1; i <= 83; i++) {
						printf("-");
					}	
						printf("\n");
        }

        
        if (totalPages == 1) {
            printf("\nDay la trang duy nhat. Bam Enter de tro ve menu.\n");
            fgets(cmd, sizeof(cmd), stdin); 
            break;
        } else {
            printf("\nNhap 's' de trang tiep, 't' de trang truoc, Enter de thoat: ");
            fgets(cmd, sizeof(cmd), stdin);
            removeNewline(cmd);

            if (strlen(cmd) == 0) { 
                break;
            }
            if (cmd[0] == 's' || cmd[0] == 'S') {
                if (page < totalPages) page++;
                else printf("Ban dang o trang cuoi!\n");
            } else if (cmd[0] == 't' || cmd[0] == 'T') {
                if (page > 1) page--;
                else printf("Ban dang o trang dau!\n");
            } else {
                printf("Lua chon khong hop le, tro ve menu.\n");
                break;
            }
        }
    }
	system("cls");
}




void toLowerStr(char *s){
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') {
            s[i] = s[i] + 32;   
        }
    }
}

void searchEmployee(){
    if (empCount == 0) {
        printf("Danh sach rong.\n");
        return;
    }

    char key[LINEBUF];
    printf("\n--- TIM KIEM NHAN VIEN THEO TEN ---\n");

    while (1) {
        printf("Nhap tu khoa (ten hoac 1 phan ten): ");
        readLine(key, sizeof(key));
        if (isEmpty(key)) {
            printf("Tu khoa khong duoc rong.\n");
            continue;
        }
        break;
    }

    int found = 0;
    for (int i = 0; i < empCount; i++) {

        char nameLower[50];
        char keyLower[LINEBUF];

        strcpy(nameLower, employees[i].name);
        strcpy(keyLower, key);

        toLowerStr(nameLower);
        toLowerStr(keyLower);

        if (strstr(nameLower, keyLower) != NULL) {

            if (!found) {
                printf("\nKet qua tim kiem:\n");
                printf("%-6s | %-25s | %-20s | %-10s | %-8s\n",
                       "ID", "Ten", "Chuc vu", "Luong", "Ngay");
                printf("-----------------------------------------------------------\n");
            }

            printf("%-6s | %-25s | %-20s | %-10.0f | %-8d\n",
                   employees[i].empId,
                   employees[i].name,
                   employees[i].position,
                   employees[i].baseSalary,
                   employees[i].workDay);

            found = 1;
        }
    }

    if (!found)
        printf("\nKhong tim thay nhan vien phu hop.\n");

    printf("\n--> An Enter de tro ve menu.");
    getchar();
    system("cls");
}



void sortEmployee(){
    if (empCount < 2) {
        printf("Khong co gi de sap xep.\n");
        return;
    }

    char buf[LINEBUF];
    int choice = 0;
    while (1) {
        printf("\n--- SAP XEP THEO LUONG ---\n");
        printf("1. Tang dan\n2. Giam dan\nChon (1/2): ");
        readLine(buf, sizeof(buf));
        if (isEmpty(buf)) {
            printf("Khong duoc rong.\n");
            continue;
        }
        if (sscanf(buf, "%d", &choice) != 1 || (choice != 1 && choice != 2)) {
            printf("Chon 1 hoac 2.\n");
            continue;
        }
        break;
    }

    for (int i = 0; i < empCount - 1; i++) {
        for (int j = i + 1; j < empCount; j++) {
            int cond = (choice == 1) ? (employees[i].baseSalary > employees[j].baseSalary)
                                     : (employees[i].baseSalary < employees[j].baseSalary);
            if (cond) {
                Employee tmp = employees[i];
                employees[i] = employees[j];
                employees[j] = tmp;
            }
        }
    }
    printf("Da sap xep xong. An Enter de mo menu.\n");
    getchar();
    system("cls");
}	



void clockIn() {
    if (empCount == 0) {
        printf("\nDanh sach rong!\n");
        return;
    }

    char id[20], date[20], buf[LINEBUF];
    int idx;

    printf("\n=== CHAM CONG ===\n");

    while (1) {
        printf("Nhap ma NV: ");
        readLine(id, sizeof(id));

        if (isEmpty(id)) {
            printf("Khong duoc rong!\n");
            continue;
        }

        idx = findEmployeeIndex(id);
        if (idx == -1) {
            printf("Khong tim thay nhan vien!\n");
            continue;
        }
        break;
    }

    int day, month, year;
    while (1) {
        printf("Nhap ngay (dd/mm/yyyy): ");
        readLine(date, sizeof(date));

        if (sscanf(date, "%d/%d/%d", &day, &month, &year) != 3) {
            printf("Dinh dang sai!\n");
            continue;
        }

        int maxDay = daysInMonth(month, year);
        if (day < 1 || month < 1 || month > 12 || day > maxDay) {
            printf("Ngay thang khong hop le!\n");
            continue;
        }

        break;
    }

    char realDate[20];
    sprintf(realDate, "%02d/%02d/%04d", day, month, year);

    
    for (int i = 0; i < tsCount; i++) {
        if (strcmp(timeSheets[i].empId, id) == 0 &&
            strcmp(timeSheets[i].date, realDate) == 0) {
            printf("Da cham cong (DI LAM) ngay nay roi!\n");
            return;
        }
    }

    char status[20];
    while (1) {
        printf("1. Di lam\n2. Nghi lam\nChon: ");
        readLine(buf, sizeof(buf));

        if (strcmp(buf, "1") == 0) {
            strcpy(status, "Di lam");
            employees[idx].workDay++;

            
            timeSheet ts;
            sprintf(ts.logId, "%03d", tsCount + 1);
            strcpy(ts.empId, id);
            strcpy(ts.date, realDate);
            strcpy(ts.status, status);
            timeSheets[tsCount++] = ts;

            break;
        }
        else if (strcmp(buf, "2") == 0) {
            strcpy(status, "Nghi lam");

            break;
        }

        printf("Chi duoc nhap 1 hoac 2!\n");
    }

    printf("Cham cong thanh cong! Nhan Enter de mo menu.\n");
    readLine(buf, sizeof(buf));
    system("cls");
}


void viewTimeSheet(){
    if (empCount == 0) {
        printf("\nChua co nhan vien!\n");
        return;
    }

    char id[20];
    int idx;

    printf("\n=== XEM BANG CHAM CONG THEO THANG ===\n");

    
    while (1) {
        printf("Nhap ma nhan vien: ");
        fgets(id, sizeof(id), stdin);
        removeNewline(id);

        if (strlen(id) == 0) {
            printf("Khong duoc rong!\n");
            continue;
        }

        idx = findEmployeeIndex(id);
        if (idx == -1) {
            printf("Khong tim thay nhan vien!\n");
            continue;
        }
        break;
    }

    
    int month, year;
    char buf[50];

    while (1) {
        printf("Nhap thang va nam (mm/yyyy): ");
        fgets(buf, sizeof(buf), stdin);
        removeNewline(buf);

        if (sscanf(buf, "%d/%d", &month, &year) != 2) {
            printf("Sai dinh dang! Vi du: 11/2025\n");
            continue;
        }

        if (month < 1 || month > 12 || year < 1900) {
            printf("Thang/nam khong hop le!\n");
            continue;
        }

        break;
    }

    int maxDay = daysInMonth(month, year);

    printf("\n=== Bang cham cong cua %s - %s (%02d/%d) ===\n",
           employees[idx].empId, employees[idx].name, month, year);

    printf("---------------------------------------------\n");
    printf("| %-4s | %-12s | %-12s |\n", "Ngay", "Trang thai", "Ghi chu");
    printf("---------------------------------------------\n");

    
    for (int d = 1; d <= maxDay; d++) {
        char dateStr[20];
        sprintf(dateStr, "%02d/%02d/%04d", d, month, year);

        char status[20] = "Nghi lam";  
        char note[20]   = "Khong cong"; 

        for (int i = 0; i < tsCount; i++) {
            if (strcmp(timeSheets[i].empId, id) == 0 &&
                strcmp(timeSheets[i].date, dateStr) == 0) {

                strcpy(status, timeSheets[i].status);
                strcpy(note, "Co cong");  
                break;
            }
        }

        printf("| %-4d | %-12s | %-12s |\n", d, status, note);
        printf("---------------------------------------------\n");
    }

    printf("\nNhan Enter de tro ve menu.");
    getchar();
    system("cls");
}




int main(){
	Employee e1 = {"nv01", "Tran Tuan Anh", "Chu tich",15000,7};
	Employee e2 = {"nv02", "Nguyen Hoang Khang", "Pho chu tich",10000,15};
	Employee e3 = {"nv03", "Tran Ngoc Son", "Giam doc",5000,31};
	Employee e4 = {"nv04", "Bui Huu Nhan", "Quan ly",3500,31};
	Employee e5 = {"nv05", "Nguyen Cao Nguyen", "Bao Ve",500,60};
	Employee e6 = {"nv06", "Nguyen Le Quoc Khanh", "Nhan vien",1000,31};
	Employee e7 = {"nv07", "Lam Tung Duong", "Thu ky chu tich",3000,31};
	Employee e8 = {"nv08", "Nguyen Thi Khanh Huyen", "Thu ky pho chu tich",2000,31};
	Employee e9 = {"nv09", "Nguyen Linh Lang", "Thu ky giam doc",1500,31};
	Employee e10 = {"nv10", "Chu Doan Nguyen", "Nhan vien",1000,31};
	Employee e11 = {"nv11", "Ngo Xuan Tai", "Nhan Vien",1000,31};
	Employee e12 = {"nv12","Pham Trung Hieu","Bao ve",450,60};
	
	employees[0] = e1;
	employees[1] = e2;
	employees[2] = e3;
	employees[3] = e4;
	employees[4] = e5;
	employees[5] = e6;
	employees[6] = e7;
	employees[7] = e8;
	employees[8] = e9;
	employees[9] = e10;
	employees[10] = e11;
	employees[11] = e12;
	
	empCount = 12;
		
    int choice;
  	char buf[LINEBUF];
    do {
        printf("\n|-------------------------------------|\n");
		printf("|--- QUAN LY NHAN VIEN & CHAM CONG ---|\n");
		printf("|-------------------------------------|\n");
        printf("|1. Them nhan vien moi (F01)          |\n");
        printf("|2. Cap nhat ho so (F02)              |\n");
        printf("|3. Xoa nhan vien (F03)               |\n");
        printf("|4. Hien thi danh sach (F04)          |\n");
        printf("|5. Tim kiem nhan vien (F05)          |\n");
        printf("|6. Sap xep theo luong (F06)          |\n");
        printf("|7. Cham cong (F07)                   |\n");
        printf("|8. Xem bang cong (F08)               |\n");
        printf("|0. Thoat                             |\n");
        printf("|-------------------------------------|\n");
        
while (1) {
            printf("\nNhap lua chon: ");
            readLine(buf, sizeof(buf));
            if (isEmpty(buf)){ 
				printf("\n=> Khong duoc de trong.\n"); 
				continue; 
			}
            if (sscanf(buf, "%d", &choice) != 1) { 
				printf("Vui long nhap so (0-8).\n"); 
					continue;
		 	}
            break;
        }


        switch (choice) {
            case 1: 
			addEmployee(); 
				break;
            case 2: 
			updateEmployee();
				 break;
            case 3:
            	deleteEmployee();
				 break;
            case 4:
				printEmployee();
				 break;
            case 5: 
            	searchEmployee();
				 break;
            case 6: 
            	sortEmployee();
				 break;
            case 7: 
            	clockIn();
				 break;
            case 8: 
            	viewTimeSheet();
				 break;
            case 0: 
			printf("Ket thuc chuong trinh.\n");
				 return 0;
            default: printf("Lua chon khong hop le!\n");
            break;

	
        }
    } while (choice != 0);

    return 0;
}





    
