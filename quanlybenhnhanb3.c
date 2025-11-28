#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    char cardId[10];
    char name[50];
    char phone[15];
    double debt;
    int visitDays;
} Patient;

Patient patients[100];
int patientCount = 0;

void inputPatient(Patient *patient, int *length){
    int size, i, j;
    do {
        printf("Nhap vao so benh nhan muon them: ");
        scanf("%d", &size);
        while(getchar() != '\n');
        if(size <= 0){
            printf("So luong khong hop le, vui long nhap lai\n");
        } else if(*length + size > 100){
            printf("Khong du cho chua! Chi con %d vi tri\n", 100 - *length);
        } else break;
    } while(1);

    printf("\n----- Them benh nhan -----\n");
    for(i = 0; i < size; i++){
        printf("Nhap thong tin benh nhan thu %d:\n", *length + i + 1);

        do {
            printf("Nhap vao ID cua benh nhan (La so, khong rong): ");
            fgets(patient[*length + i].cardId, sizeof(patient[*length + i].cardId), stdin);
            patient[*length + i].cardId[strcspn(patient[*length + i].cardId, "\n")] = 0;
            if(strlen(patient[*length + i].cardId) == 0){
                printf("ID khong duoc rong, vui long nhap lai\n");
                continue;
            }
            for(j = 0; j < *length + i; j++){
                if(strcmp(patient[j].cardId, patient[*length + i].cardId) == 0){
                    printf("ID da ton tai, vui long nhap lai\n");
                    break;
                }
            }
            if(j == *length + i) break;
        } while(1);

        do {
            printf("Nhap ten benh nhan: ");
            fgets(patient[*length + i].name, sizeof(patient[*length + i].name), stdin);
            patient[*length + i].name[strcspn(patient[*length + i].name, "\n")] = 0;
            if(strlen(patient[*length + i].name) == 0)
                printf("Ten khong duoc rong, vui long nhap lai\n");
            else break;
        } while(1);

        do {
            printf("Nhap so dien thoai: ");
            fgets(patient[*length + i].phone, sizeof(patient[*length + i].phone), stdin);
            patient[*length + i].phone[strcspn(patient[*length + i].phone, "\n")] = 0;
            if(strlen(patient[*length + i].phone) == 0)
                printf("So dien thoai khong duoc rong, vui long nhap lai\n");
            else break;
        } while(1);

        do {
            printf("Nhap cong no (>0): ");
            scanf("%lf", &patient[*length + i].debt);
            while(getchar() != '\n');
            if(patient[*length + i].debt <= 0)
                printf("Cong no phai > 0, vui long nhap lai\n");
            else break;
        } while(1);

        patient[*length + i].visitDays = 0;
    }
    *length += size;
}

void updatePatient(Patient *patient, int length){
    char id[10];
    int i;
    printf("\n----- Cap nhat thong tin benh nhan -----\n");
    printf("Nhap ID benh nhan can cap nhat: ");
    scanf("%s", id);
    while(getchar() != '\n');

    for(i = 0; i < length; i++){
        if(strcmp(patient[i].cardId, id) == 0){
            printf("Da tim thay benh nhan!\n");

            do {
                printf("Nhap ten moi: ");
                fgets(patient[i].name, sizeof(patient[i].name), stdin);
                patient[i].name[strcspn(patient[i].name, "\n")] = 0;
                if(strlen(patient[i].name) == 0)
                    printf("Ten khong duoc rong, vui long nhap lai\n");
                else break;
            } while(1);

            do {
                printf("Nhap so dien thoai moi: ");
                fgets(patient[i].phone, sizeof(patient[i].phone), stdin);
                patient[i].phone[strcspn(patient[i].phone, "\n")] = 0;
                if(strlen(patient[i].phone) == 0)
                    printf("So dien thoai khong duoc rong, vui long nhap lai\n");
                else break;
            } while(1);

            do {
                printf("Nhap cong no moi (>=0): ");
                scanf("%lf", &patient[i].debt);
                while(getchar() != '\n');
                if(patient[i].debt < 0)
                    printf("Cong no phai >= 0, vui long nhap lai\n");
                else break;
            } while(1);

            printf("Cap nhat thong tin thanh cong!\n");
            return;
        }
    }

    printf("Khong tim thay benh nhan co ID nay!\n");
}

void dischargePatient(Patient *patient, int *length){
    char cardId[10];
    int i,j;
    if(*length==0){
        printf("Danh sach benh nhan trong!\n");
        return;
    }
    do{
        printf("Nhap ID benh nhan xuat vien: "); 
        fgets(cardId,sizeof(cardId),stdin);
        cardId[strcspn(cardId,"\n")] = 0;
        if(strlen(cardId)==0){
            printf("ID benh nhan khong duoc de trong, vui long nhap lai!\n");
        }
    }while(strlen(cardId)==0);

    for(i = 0; i < *length; i++){
        if(strcmp(patient[i].cardId, cardId) == 0){
            printf("Da tim thay benh nhan\n");
            break;
        }
    }
    if(i==*length){
        printf ("Khong tim thay benh nhan!\n");
        return;
    }
    if(patient[i].debt>0){
        printf ("Canh bao: Benh nhan van con cong no: %.2lf\n",patient[i].debt);
        printf ("Benh nhan khong the xuat vien\n");
        return;
    }
    for(j=i;j<*length-1;j++){
        patient[j] = patient[j+1];
    }
    (*length)--; 
    printf ("Benh nhan da duoc xuat vien!!\n");
}

void printPatient (Patient *patient,int length){
    int i;
    if(length==0){
        printf("Danh sach benh nhan trong!\n");
        return;
    }
    int pageSize = 2;
    int currentPage = 1;
    int totalPages = (length + pageSize - 1) / pageSize;
    do{
        int start = (currentPage - 1)* pageSize;
        int end = start + pageSize;
        if(end>length){
            end=length; 
        }
        printf ("\n_________________________________ Trang %d / %d ______________________________________\n",currentPage,totalPages);
        printf ("| Ma benh nhan | Ten benh nhan      | So dien thoai  | Cong no  | So ngay kham benh |\n");
        for(i=start;i<end;i++){
            printf("| %-12s | %-18s | %-14s | %.6lf | %-17d |\n",
            patient[i].cardId,patient[i].name,patient[i].phone,patient[i].debt,patient[i].visitDays);
        }
        printf ("-------------------------------------------------------------------------------------\n");
        printf ("\n___________ Chon trang de xem _______\n");
        for (i=0;i<=totalPages;i++){
            printf("%d: Trang %d\n",i+1,i+1);
        }
        printf("0: Thoat che do xem\n ");

        printf ("Vui long nhap lua chon cua ban: ");
        if(scanf("%d",&currentPage)!=1){
            while(getchar()!='\n');
            printf("Khong hop le, vui long nhap lai\n");
            currentPage=1;
            continue;
        }
        if(currentPage ==0){
            break;
        }
        if(currentPage<1 || currentPage > totalPages ){
            printf ("Lua chon khong hop le!\n");
            currentPage =1;
        }
    }while(1);
}

void displayPatients(Patient *patient, int length){
    int i;
    if(length==0){
        printf("Danh sach benh nhan trong!\n");
        return;
    }
    printf("\n----- Danh sach benh nhan -----\n");
    printf("----------------------------------------------------------------------------\n");
    printf("| %-8s | %-20s | %-12s | %-10s | %-10s|\n",
           "ID", "Ten", "SDT", "Cong no", "So ngay kham");
    printf("----------------------------------------------------------------------------\n");
    for(i = 0; i < length; i++){
        printf("| %-8s | %-20s | %-12s | %-10.2lf | %-10d |\n",
               patient[i].cardId, patient[i].name, patient[i].phone,
               patient[i].debt, patient[i].visitDays);
    }
    printf("----------------------------------------------------------------------------\n");
}

void searchPatient(Patient *patient, int length){
    char keyword[50];
    int found = 0;
    int i;

    printf("\n----- Tim kiem benh nhan -----\n");

    do {
        printf("Nhap ten benh nhan can tim (co the nhap mot phan): ");
        fgets(keyword, sizeof(keyword), stdin);
        keyword[strcspn(keyword, "\n")] = 0;

        if(strlen(keyword) == 0){
            printf("Ten khong duoc rong, vui long nhap lai\n");
        } else break;
    } while(1);

    for(i = 0; i < length; i++){
        if(strstr(patient[i].name, keyword) != NULL){
            if(found == 0){
                printf("\nKet qua tim kiem voi tu khoa: \"%s\"\n", keyword);
                printf("----------------------------------------------------------------------------\n");
                printf("| %-8s | %-20s | %-12s | %-10s | %-10s |\n",
                       "ID", "Ten", "SDT", "Cong no", "So ngay kham");
                printf("----------------------------------------------------------------------------\n");
            }
            printf("| %-8s | %-20s | %-12s | %-10.2lf | %-10d |\n",
                   patient[i].cardId, patient[i].name, patient[i].phone,
                   patient[i].debt, patient[i].visitDays);
            found++;
        }
    }

    if(found == 0){
        printf("Khong tim thay benh nhan nao phu hop!\n");
    } else {
        printf("----------------------------------------------------------------------------\n");
    }
}

void sortByDebt(Patient *patient, int length){
    int choice;
    int i, j;
    Patient tmp;

    if(length == 0){
        printf("Danh sach benh nhan hien dang trong.\n");
        return;
    }

    printf("\n----- Sap xep benh nhan theo cong no -----\n");
    printf("Lua chon:\n");
    printf("1  Sap tang dan\n");
    printf("2  Sap giam dan\n");
    printf("Nhap lua chon cua ban: ");
    scanf("%d", &choice);
    while(getchar() != '\n');

    if(choice != 1 && choice != 2){
        printf("Lua chon khong hop le!\n");
        return;
    }

    for(i = 0; i < length - 1; i++){
        for(j = i + 1; j < length; j++){
            int doiCho = (choice == 1 && patient[i].debt > patient[j].debt) ||
                         (choice == 2 && patient[i].debt < patient[j].debt);
            if(doiCho){
                tmp = patient[i];
                patient[i] = patient[j];
                patient[j] = tmp;
            }
        }
    }

    printf("\nDanh sach benh nhan sau khi sap xep:\n");
    printf("---------------------------------------------------------------\n");
    printf("| %-8s | %-20s | %-12s | %-10s | %-10s |\n",
           "ID", "Ten", "SDT", "Cong no", "So ngay kham");
    printf("---------------------------------------------------------------\n");
    for(i = 0; i < length; i++){
        printf("| %-8s | %-20s | %-12s | %-10.0lf | %-10d |\n",
               patient[i].cardId, patient[i].name, patient[i].phone,
               patient[i].debt, patient[i].visitDays);
    }
    printf("---------------------------------------------------------------\n");
}

int main(){
    int length = 0;
    int choice;
    do{
        printf("\n==================== MENU =====================\n");
        printf("| %-44s|\n","1. Tiep nhan benh nhan");
        printf("| %-44s|\n","2. Cap nhat thong tin benh nhan");
        printf("| %-44s|\n","3. Xuat vien");
        printf("| %-44s|\n","4. Hien thi danh sach benh nhan");
        printf("| %-44s|\n","5. Tim kiem benh nhan");
        printf("| %-44s|\n","6. Sap xep danh sach benh nhan");
        printf("| %-44s|\n","9. Thoat chuong trinh");
        printf("===============================================\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &choice);
        while(getchar() != '\n');

        switch(choice){
            case 1: {
                printf("\nChon tinh nang 1 ----- Them benh nhan -----\n");
                inputPatient(patients, &length);
                break;
            }
            case 2: {
                printf("\nChon tinh nang 2 ----- Cap nhat thong tin benh nhan -----\n");
                updatePatient(patients, length);
                break;
            }
            case 3: {
                printf("\nChon tinh nang 3 ----- Xuat vien -----\n");
                dischargePatient(patients,&length);
                break;
            }
            case 4: {
                printf("\nChon tinh nang 4 ----- Hien thi danh sach benh nhan -----\n");
                displayPatients(patients, length);
                break;
            }
            case 5: {
                printf("\nChon tinh nang 5 ----- Tim kiem benh nhan -----\n");
                searchPatient(patients, length);
                break;
            }
            case 6: {
                printf("\nChon tinh nang 6 ----- Sap xep danh sach benh nhan -----\n");
                sortByDebt(patients, length);
                break;
            }
            case 9: {
                printf("\nChon tinh nang 9 ----- Thoat chuong trinh -----\n");
                printf("Tam biet!\n");
                break;
            }
            default:
                printf("Lua chon khong hop le, vui long chon lai\n");
        }
    } while(choice != 9);
    return 0;
}

