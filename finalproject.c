#include<stdio.h>
#include<string.h>

struct patient {
    char patname[30];
    int age;   
    char mode;   // mode = E/N
    int room;
    long phone;
    char status[20];  
};

void read(FILE *fp) {
    printf("MODE = E (EMERGENCY) , MODE = N (NORMAL)\n\n");

    char ch;
    while((ch=fgetc(fp)) != EOF) {
        putchar(ch);
    }
}

// Input 
void input(FILE *fp) {
    int size;
    printf("\n\nENTER QUANTITY OF NEW PATIENT : ");
    scanf("%d", &size);

    struct patient p[size];

    for (int a = 0; a < size; a++) {
        printf("\nENTER DETAILS FOR PATIENT [%d]:\n", a + 1);

        printf("NAME: ");
        scanf(" %[^\n]", p[a].patname);

        printf("AGE: ");
        scanf("%d", &p[a].age);

        printf("MODE (E for Emergency / N for Normal): ");
        scanf(" %c", &p[a].mode);

        printf("ROOM NUMBER: ");
        scanf("%d", &p[a].room);

        printf("PHONE NUMBER: ");
        scanf("%li", &p[a].phone);

        strcpy(p[a].status, "Admitted");  

        fprintf(fp, "Name : %s\nAge  : %d\nMode : %c\nRoom : %d\nPhone: %li\nStatus: %s\n\n",
                p[a].patname, p[a].age, p[a].mode, p[a].room, p[a].phone, p[a].status);
    }

    printf("\n Patient details saved successfully!\n");
}

int main() {
    printf("\n\n\n\n ==========<   WELCOME TO HOSPITAL PATIENT MANAGEMENT PROGRAM >==========\n\n\n");

    int d;

menu:
    printf("FOR  SEE ALL           PATIENT    DETAIL ENTER [ 1 ] \n\n");
    printf("FOR  SEE ALL EMERGENCY PATIENT    DETAIL ENTER [ 2 ] \n\n");
    printf("FOR  SUBMIT     NEW    PATIENT    DETAIL ENTER [ 3 ] \n\n");
    printf("FOR  SEARCH     OLD    PATIENT    DETAIL ENTER [ 4 ] \n\n");
    printf("FOR  DISCHARGE  OLD    PATIENT    DETAIL ENTER [ 5 ] \n\n");
    printf("FOR  DELETE     OLD    PATIENT    DETAIL ENTER [ 6 ] \n\n");
    printf("FOR  UPDATE     OLD    PATIENT    DETAIL ENTER [ 7 ] \n\n");
    printf("FOR  EXIT       THIS   PROGRAM    PLEASE ENTER [ 8 ] \n\n\n");

    printf("ENTER YOUR CHOICE : ");
    scanf("%d", &d);

    getchar();
    FILE *fp=fopen("hospital.txt","a+");

    if(fp==NULL) {
        printf("FILE DID NOT OPEN YET !\n\nPLEASE TRY AGAIN LATER....\n");
        return 0;
    }

    // read all
    if(d==1) {
        rewind(fp);
        read(fp);
    }

    // add new patient 
    else if (d==3) {
        input(fp);
    }

    // emergency patients 
    else if(d==2) {
        char name1[30], status1[20];
        int age1, room1;
        char mode1;
        long phone1;

        rewind(fp);
        printf("\n\nEMERGENCY PATIENT LIST:\n");

        while(fscanf(fp, "Name : %[^\n]\nAge  : %d\nMode : %c\nRoom : %d\nPhone: %li\nStatus: %[^\n]\n\n",
                     name1, &age1, &mode1, &room1, &phone1, status1) == 6) {
            if (mode1 == 'E' || mode1 == 'e') {
                printf("\n-----------------------------");
                printf("\nNAME   : %s", name1);
                printf("\nAGE    : %d", age1);
                printf("\nMODE   : %c", mode1);
                printf("\nROOM   : %d", room1);
                printf("\nPHONE  : %li", phone1);
                printf("\nSTATUS : %s", status1);
            }
        }
    }

    // search patient
    else if(d==4) {
        char name1[30], name2[30], status1[20];
        int age1, room1;
        char mode1;
        long phone1;
        int found = 0;

        rewind(fp);
        printf("ENTER PATIENT NAME FOR SEARCH : ");
        scanf(" %[^\n]", name2);

        while(fscanf(fp,"Name : %[^\n]\nAge  : %d\nMode : %c\nRoom : %d\nPhone: %li\nStatus: %[^\n]\n\n",
                     name1, &age1, &mode1, &room1, &phone1, status1) == 6) {
            if(strcmp(name2, name1) == 0) {
                found = 1;
                printf("\n-----------------------------");
                printf("\nNAME   : %s", name1);
                printf("\nAGE    : %d", age1);
                printf("\nMODE   : %c", mode1);
                printf("\nROOM   : %d", room1);
                printf("\nPHONE  : %li", phone1);
                printf("\nSTATUS : %s", status1);
            }
        }

        if(!found) {
            printf("\nPATIENT NOT FOUND !");
        }
    }

    // discharge patient
    else if(d==5) {
        char name1[30], name2[30], status1[20];
        int age1, room1;
        char mode1;
        long phone1;
        int found = 0;

        rewind(fp);
        printf("ENTER PATIENT NAME FOR DISCHARGE : ");
        scanf(" %[^\n]", name2);

        FILE *temp = fopen("temp.txt", "w");

        while(fscanf(fp,"Name : %[^\n]\nAge  : %d\nMode : %c\nRoom : %d\nPhone: %li\nStatus: %[^\n]\n\n",
                     name1, &age1, &mode1, &room1, &phone1, status1) == 6) {
            if(strcmp(name2, name1) == 0) {
                found = 1;
                strcpy(status1, "Discharged");
            }

            fprintf(temp,"Name : %s\nAge  : %d\nMode : %c\nRoom : %d\nPhone: %li\nStatus: %s\n\n",
                    name1, age1, mode1, room1, phone1, status1);
        }

        fclose(fp);
        fclose(temp);

        remove("hospital.txt");
        rename("temp.txt", "hospital.txt");

        if(found) {
            printf("\n PATIENT DISCHARGED SUCCESSFULLY!\n");
        } else {
            printf("\n PATIENT NOT FOUND!\n");
        }

        fp = fopen("hospital.txt", "r");
        printf("\nUPDATED PATIENT LIST:\n\n");
        read(fp);
        fclose(fp);
    }

    // delete patient 
    else if(d==6) {
        char name1[30], name2[30], status1[20];
        int age1, room1;
        char mode1;
        long phone1;
        int found = 0;

        rewind(fp);
        printf("ENTER PATIENT NAME FOR DELETE : ");
        scanf(" %[^\n]", name2);

        FILE *temp = fopen("temp.txt", "w");

        while(fscanf(fp,"Name : %[^\n]\nAge  : %d\nMode : %c\nRoom : %d\nPhone: %li\nStatus: %[^\n]\n\n",
                     name1, &age1, &mode1, &room1, &phone1, status1) == 6) {
            if(strcmp(name2, name1) != 0) {
                fprintf(temp,"Name : %s\nAge  : %d\nMode : %c\nRoom : %d\nPhone: %li\nStatus: %s\n\n",
                        name1, age1, mode1, room1, phone1, status1);
            } else {
                found = 1;
            }
        }

        fclose(fp);
        fclose(temp);

        remove("hospital.txt");
        rename("temp.txt", "hospital.txt");

        if(found) {
            printf("\n PATIENT DELETED SUCCESSFULLY!\n");
        } else {
            printf("\n PATIENT NOT FOUND!\n");
        }
    }

    // update patient 
    else if(d==7) {
        char name1[30], name2[30], status1[20];
        int age1, room1;
        char mode1;
        long phone1;
        int found = 0;

        rewind(fp);
        printf("ENTER PATIENT NAME TO UPDATE : ");
        scanf(" %[^\n]", name2);

        FILE *temp = fopen("temp.txt", "w");

        while(fscanf(fp,"Name : %[^\n]\nAge  : %d\nMode : %c\nRoom : %d\nPhone: %li\nStatus: %[^\n]\n\n",
                     name1, &age1, &mode1, &room1, &phone1, status1) == 6) {
            if(strcmp(name2, name1) == 0) {
                found = 1;
                printf("\nPATIENT FOUND! ENTER NEW DETAILS:\n");

                printf("NEW NAME: ");
                scanf(" %[^\n]", name1);

                printf("NEW AGE: ");
                scanf("%d", &age1);

                printf("NEW MODE (E/N): ");
                scanf(" %c", &mode1);

                printf("NEW ROOM NUMBER: ");
                scanf("%d", &room1);

                printf("NEW PHONE NUMBER: ");
                scanf("%li", &phone1);

                printf("NEW STATUS: ");
                scanf(" %[^\n]", status1);
            }

            fprintf(temp,"Name : %s\nAge  : %d\nMode : %c\nRoom : %d\nPhone: %li\nStatus: %s\n\n",
                    name1, age1, mode1, room1, phone1, status1);
        }

        fclose(fp);
        fclose(temp);

        remove("hospital.txt");
        rename("temp.txt", "hospital.txt");

        if(found) {
            printf("\n PATIENT UPDATED SUCCESSFULLY!\n");
        } else {
            printf("\n PATIENT NOT FOUND!\n");
        }
    }

    // exit 
    else if(d==8) {
        fclose(fp);
        printf("\n\nTHANK YOU FOR USING MY PROGRAM !\n");
        return 0;
    }

    else {
        printf("\n INVALID INPUT !\n TRY AGAIN \n\n");
        fclose(fp);
        goto menu;      //ai se
    }

    fclose(fp);

    printf("\n\nFOR GO TO MAIN MENU ENTER [ 1 ]  OR ANY KEY FOR EXIT  : ");
    scanf("%d",&d);
    if(d==1){
        goto menu;
    }
    else{
        printf("\n\n THANK YOU FOR USING PROGRAM ! ");
    }
    
    return 0;
}
//https://www.loom.com/share/daf58c06107c4962be8d2461d65f1959?sid=d1ee155b-f236-410f-b2d2-bb9213255c9f