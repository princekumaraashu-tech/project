#include<stdio.h>
#include<string.h>

struct patient{
char patname[30];
int age;   
char mode;   //mode =           // structure
int room;
long phone;

};




void read(FILE *fp){

printf("MODE = E (EMERGENCY) , MODE =N (NORMAL)\n\n");

char ch;                                     //readin function
while(( ch=fgetc(fp)) !=EOF){

  putchar(ch);

    
}

}




            //input
    

void input(FILE *fp) {                         //input funtion
    int size;
    printf("\n\nENTER QUANTITY OF NEW PATIENT : ");
    scanf("%d", &size);
    struct patient p[size];

    for (int a = 0; a < size; a++) {
        printf("\nENTER DETAILS FOR PATIENT [%d]:\n", a + 1);

        printf("NAME: ");
        scanf(" %[^\n]", p[a].patname);     // SAFE FOR SRING INPUT

        printf("AGE: ");
        scanf("%d", &p[a].age);

        printf("MODE (E for Emergency / N for Normal): ");
        scanf(" %c", &p[a].mode);

        printf("ROOM NUMBER: ");
        scanf("%d", &p[a].room);

        printf("PHONE NUMBER: ");
        scanf("%li", &p[a].phone);

        // Write to file
        fprintf(fp, "Name : %s\nAge  : %d\nMode : %c\nRoom : %d\nPhone: %li\n\n",
                p[a].patname, p[a].age, p[a].mode, p[a].room, p[a].phone);
    }

    printf("\n Patient details saved successfully!\n");
}







int main()
{
//   greeting


printf("\n\n\n\n           ==========<   WELCOME TO HOSPITAL PATIENT MANAGMET PROGRAM >==========\n\n\n");

int d;                         //deseion

printf("FOR  SEE  ALL             PATEINT    DETAIL ENTER    [  1  ] \n\n");

printf("FOR  SEE  ALL   EMERGENCY PATEINT    DETAIL ENTER    [  2  ] \n\n");

printf("FOR  SUBMIT        NEW    PATEINT    DETAIL ENTER    [  3  ] \n\n");

printf("FOR  SEARCH        OLD    PATIENT    DETAIL ENTER    [  4  ] \n\n");

printf("FOR  DELETE        OLD    PATEINT    DETAIL ENTER    [  5  ] \n\n");

printf("FOR  UPDATE        OLD    PATIENT    DETAIL ENTER    [  6  ]\n\n");

printf("FOR  DESCHARGE     OLD    PATEINT    DETAIL ENTER    [  7  ] \n\n");

printf("FOR  EXIT          THIS   PROGRAM    PLEASE ENTER    [  8  ] \n\n\n");

printf("ENTER YOU CHOICE  :");
scanf("%d",&d);

getchar();
FILE *fp=fopen("hospital.txt","a+");  //open file




if(fp==NULL){
    printf("FILE DID NOT OPEN YET !\n\nPLEASE TRY AGAIN LETER....\n");
}





if(d==1){
rewind(fp);
read(fp);             //reading file


}


else if (d==3)
{
    input(fp);
}


else if(d == 2) {
    char name1[30];
    int age1;
    char mode1;
    int room1;
   long phone1;

    rewind(fp);
    printf("\n\nEMERGENCY PATIENT LIST:\n");

    while (fscanf(fp, "Name : %[^\n]\nAge  : %d\nMode : %c\nRoom : %d\nPhone: %li\n\n",name1, &age1, &mode1, &room1, &phone1) == 5) {
                  

        if (mode1 == 'E' || mode1 == 'e') {
            printf("\n-----------------------------");   //only for degin
            printf("\nNAME  : %s", name1);
            printf("\nAGE   : %d", age1);
            printf("\nMODE  : %c", mode1);
            printf("\nROOM  : %d", room1);
            printf("\nPHONE : %li", phone1);
        }
    }
}






else if(d==4){                  //searching
    char name1[30];
    char name2[30];
    int age1;
    char mode1;
    int room1;
    long phone1;
    int found = 0;   //flagg

    rewind(fp);
    printf("ENTER PATIENT NAME FOR SEARCH :");
    scanf(" %[^\n]", name2);

while(fscanf(fp,"Name : %[^\n]\nAge  : %d\nMode : %c\nRoom : %d\nPhone: %li\n\n", name1, &age1, &mode1, &room1, &phone1) == 5){
     if(strcmp(name2, name1) == 0){
            found = 1;
            printf("\n-----------------------------");
            printf("\nNAME  : %s", name1);
            printf("\nAGE   : %d", age1);
            printf("\nMODE  : %c", mode1);
            printf("\nROOM  : %d", room1);
            printf("\nPHONE : %li", phone1);
  }
}

    if(!found){
        printf("\nPATIENT NOT FOUND !");
    }
}




else if(d==5){
    char name1[30];
    char name2[30];            // delete person name
    int age1;
    char mode1;
    int room1;
    long phone1;
    int found = 0;           //search found

    rewind(fp);
    printf("ENTER PATIENT NAME FOR delete :");
    scanf(" %[^\n]", name2);

    FILE *temp = fopen("temp.txt", "w");           // temporary file

    while(fscanf(fp,"Name : %[^\n]\nAge  : %d\nMode : %c\nRoom : %d\nPhone: %li\n\n",
                 name1, &age1, &mode1, &room1, &phone1) == 5) {

        if(strcmp(name2, name1) != 0){
            fprintf(temp,"Name : %s\n", name1);
            fprintf(temp,"Age  : %d\n", age1);
            fprintf(temp,"Mode : %c\n", mode1);
            fprintf(temp,"Room : %d\n", room1);
            fprintf(temp,"Phone: %li\n\n", phone1);
        } else {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);

    remove("hospital.txt");
    rename("temp.txt", "hospital.txt");
    fp = fopen("hospital.txt", "a+");

    if(found){
        printf("\nDELETE PATIENT SUCCESSFULLY !");
    } else {
        printf("\nPATIENT NOT FOUND !");
    }
}





else if (d == 6) {                         // update
    char name1[30], name2[30];
    int age1, room1;
    char mode1;
    long phone1;
    int found = 0;

    rewind(fp);
    printf("ENTER PATIENT NAME TO UPDATE : ");
    scanf(" %[^\n]", name2);

    FILE *temp = fopen("temp.txt", "w");

    while (fscanf(fp, "Name : %[^\n]\nAge  : %d\nMode : %c\nRoom : %d\nPhone: %ld\n\n",
                  name1, &age1, &mode1, &room1, &phone1) == 5) {

        if (strcmp(name2, name1) == 0) {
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
            scanf("%ld", &phone1);
        }

        
        fprintf(temp, "Name : %s\nAge  : %d\nMode : %c\nRoom : %d\nPhone: %ld\n\n",
                name1, age1, mode1, room1, phone1);
    }

    fclose(fp);
    fclose(temp);

    remove("hospital.txt");
    rename("temp.txt", "hospital.txt");

    fp = fopen("hospital.txt", "a+");

    if (found) {
        printf("\n PATIENT UPDATED SUCCESSFULLY!\n");
    } else {
        printf("\n PATIENT NOT FOUND!\n");
    }
}







else if(d == 8){
    fclose(fp);  
    printf("\n\nTHANK YOU FOR USING my program !\n");
    
    return 0;                                          // program exit
}
else{
    printf("\n INVALID INPUT !\n TRY AGAIN \n\n");
    main();
}




int repeat = 1;
while (repeat) {
    // menu logic
    printf("\nENTER 1 TO GO BACK OR ANY OTHER KEY TO EXIT: ");
    scanf("%d", &repeat);
}

if(repeat !=1){
fclose(fp);
    printf("\n\nTHANKYOU FOR USING MY PROGRAM !");
}

    fclose(fp);
    printf("\n\nTHANKYOU FOR USING MY PROGRAM !");





return 0;
}
