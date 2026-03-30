#include <graphics.h>
#include <conio.h>
#include <string.h>
#include <stdio.h>
#include <time.h>
#include "hpdf.h"
#include <curl/curl.h>
#include <io.h>

struct Student {
    char admissionNo[20];
    char name[50];
    char phone[20];
    char email[60];      // ? NEW FIELD
    char className[20];
    char batch[40];
    char admDay[5];
    char admDate[5];
    char admYear[6];

    char leaveDay[5];
    char leaveDate[5];
    char leaveYear[6];
    int isDeleted;
};

struct FeeRecord {
    char admissionNo[20];
    char name[50];
    char payDay[5];
    char payMonth[4];
    char payYear[6];
    char feesPaid[20];   // NEW FIELD
};

struct QueryRecord {
    char queryNo[20];
    char name[50];
    char className[20];
    char phone[20];
    char reference[50];   // ? NEW FIELD
    char date[12];
};
//records
int page = 0; // 0=welcome 1=create 2=view 3=delete
int recordMenu = 0;
int batchMenu = 0;
int activeBox = 0;
int searchActive = 0;
int editBox = 0;
int editLoaded = 0;
struct Student editStudent;

//fees
int feesMenu = 0;
int feeActiveBox = 0;
int feeMonthMenu = 0;

char feeAdmNo[20] = "";
char feeDay[5] = "";
char feeMonth[4] = "";
char feeYear[6] = "";
char feeStatus[100] = "";
char checkMonth[4]="";
char checkYear[6]="";
char feeAmount[20] = "";   // NEW

int checkActiveBox=0;
int checkMonthMenu=0;

int checkResultCount=0;
char checkLines[500][300];

int checkScrollIndex=0;   // for scrolling
char emailTxt[60] = "";   // ? NEW

char nameTxt[50]="";
char phoneTxt[20]="";
char classTxt[20]="";
char batchTxt[40]="";
char admDay[5]="";
char admDate[5]="";
char admYear[6]="";
char admissionNo[20]="";
char statusMsg[100]="";
char searchAdmNo[20]="";

int remainingActiveBox=0;
int remainingMonthMenu=0;

char remainingMonth[4]="";
char remainingYear[6]="";

int remainingCount=0;
char remainingLines[500][300];

int remainingScrollIndex=0;
char remainingStatus[100] = "";


int resultCount = 0;
char resultLines[50][400];

// ===== QUERY MODULE =====
int queryMenu = 0;
int queryPage = 0; // 0=new, 1=check

int queryActiveBox = 0;
int queryMonthMenu = 0;

char queryName[50] = "";
char queryClass[20] = "";
char queryPhone[20] = "";
char queryMonth[4] = "";
char queryYear[6] = "";
char queryNo[20] = "";
char queryStatus[100] = "";

int queryResultCount = 0;
char queryLines[500][300];
int queryScrollIndex = 0;
char queryReference[50] = "";

int showRestoreButton = 0;
struct Student restoreStudent;

void box(int x1,int y1,int x2,int y2){ rectangle(x1,y1,x2,y2); }

void inputBox(int x1,int y1,int x2,int y2,int active)
{
    if(active)
        setcolor(RED);
    else
        setcolor(BLACK);

    box(x1,y1,x2,y2);
    setcolor(BLACK);
}

void drawText(int x, int y, const char* txt)
{
    outtextxy(x, y, (char*)txt);
}

void clearFields(){
    nameTxt[0]=phoneTxt[0]=emailTxt[0]=classTxt[0]=batchTxt[0]=0;
    admDay[0]=admDate[0]=admYear[0]=0;
}

void generateAdmissionNo(){

    FILE *fp;
    struct Student s;
    int maxNo = 0;
    int num;

    // Check records.dat
    fp = fopen("records.dat","rb");
    if(fp){
        while(fread(&s,sizeof(s),1,fp)){
            sscanf(s.admissionNo,"ADM%d",&num);
            if(num > maxNo)
                maxNo = num;
        }
        fclose(fp);
    }

    // Check deleted.dat
    fp = fopen("deleted.dat","rb");
    if(fp){
        while(fread(&s,sizeof(s),1,fp)){
            sscanf(s.admissionNo,"ADM%d",&num);
            if(num > maxNo)
                maxNo = num;
        }
        fclose(fp);
    }

    sprintf(admissionNo,"ADM%03d",maxNo + 1);
}

int isDuplicate(){
    FILE *fp=fopen("records.dat","rb");
    struct Student s;
    if(!fp) return 0;

    while(fread(&s,sizeof(s),1,fp)){
        if(strcmp(s.name,nameTxt)==0 &&
           strcmp(s.className,classTxt)==0 &&
           strcmp(s.batch,batchTxt)==0 &&
           strcmp(s.admDay,admDay)==0 &&
           strcmp(s.admDate,admDate)==0 &&
           strcmp(s.admYear,admYear)==0){
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

void generateQueryNo(){

    FILE *fp;
    struct QueryRecord q;
    int maxNo = 0, num;

    fp = fopen("queries.dat","rb");

    if(fp){
        while(fread(&q,sizeof(q),1,fp)){
            sscanf(q.queryNo,"QRY%d",&num);
            if(num > maxNo) maxNo = num;
        }
        fclose(fp);
    }

    sprintf(queryNo,"QRY%03d",maxNo+1);
}

void saveQuery(){

    if(strlen(queryName)==0 || strlen(queryClass)==0 || strlen(queryPhone)==0){
	    strcpy(queryStatus,"Fill All Fields!");
	    return;
	}
	
	// ? Handle empty reference
	if(strlen(queryReference)==0){
	    strcpy(queryReference,"N/A");
	}

    generateQueryNo();

    FILE *fp = fopen("queries.dat","ab");
    if(!fp){
        strcpy(queryStatus,"File Error!");
        return;
    }

    struct QueryRecord q;

    strcpy(q.queryNo,queryNo);
    strcpy(q.name,queryName);
    strcpy(q.className,queryClass);
    strcpy(q.phone,queryPhone);
    strcpy(q.reference, queryReference);
    time_t t = time(NULL);
	struct tm *tm_info = localtime(&t);	
	sprintf(q.date, "%02d-%02d-%04d",
	        tm_info->tm_mday,
	        tm_info->tm_mon + 1,
	        tm_info->tm_year + 1900);
    fwrite(&q,sizeof(q),1,fp);
    fclose(fp);

    strcpy(queryStatus,"Query Saved!");

    queryName[0]=queryClass[0]=queryPhone[0]=0;
    queryReference[0]=0;
}

void loadQueries(){

    queryResultCount = 0;
    queryStatus[0] = 0;   // CLEAR old status

    FILE *fp = fopen("queries.dat","rb");
    struct QueryRecord q;

    if(!fp){
        strcpy(queryStatus,"No queries in this month yet");
        return;
    }

    while(fread(&q,sizeof(q),1,fp)){

        int d,m,y;
        sscanf(q.date,"%d-%d-%d",&d,&m,&y);

        char *months[12]={"Jan","Feb","Mar","Apr","May","Jun",
                          "Jul","Aug","Sep","Oct","Nov","Dec"};

        // Convert month number ? text
        char fileMonth[4];
        strcpy(fileMonth, months[m-1]);

        char fileYear[6];
        sprintf(fileYear,"%d",y);

        // FILTER by selected month & year
        if(strcmp(fileMonth, queryMonth)==0 &&
           strcmp(fileYear, queryYear)==0){

            sprintf(queryLines[queryResultCount],
                    "%s | %s | %s | %s | %s | %s",
                    q.queryNo,
                    q.name,
                    q.className,
                    q.phone,
                    q.date,
					q.reference);

            queryResultCount++;
        }
    }

    fclose(fp);

    // ? IF NO MATCH FOUND
    if(queryResultCount == 0){
        strcpy(queryStatus,"No queries in this month yet");
    }

    queryScrollIndex = 0;   // RESET SCROLL
}

void saveRecord(){

    if(isDuplicate()){
        strcpy(statusMsg,"Duplicate Entry Entered!");
        return;
    }

    FILE *fp = fopen("records.dat","ab");
    if(!fp){
        strcpy(statusMsg,"File Error!");
        return;
    }

    struct Student s;

    generateAdmissionNo();

    // Copy basic details
    strcpy(s.admissionNo, admissionNo);
    strcpy(s.name, nameTxt);
    strcpy(s.phone, phoneTxt);
    strcpy(s.email, emailTxt);   // ? ADD THIS
    strcpy(s.className, classTxt);
    strcpy(s.batch, batchTxt);
    strcpy(s.admDay, admDay);
    strcpy(s.admDate, admDate);
    strcpy(s.admYear, admYear);

    // Initialize deletion fields
    s.leaveDay[0]  = 0;
    s.leaveDate[0] = 0;
    s.leaveYear[0] = 0;
    s.isDeleted = 0;

    fwrite(&s, sizeof(s), 1, fp);
    fclose(fp);

    strcpy(statusMsg,"Entry Successful!");
    clearFields();
}

void performSearch(){

    resultCount = 0;
    struct Student s;

    // -------- Search Active Records --------
    FILE *fp = fopen("records.dat","rb");
    if(fp){
        while(fread(&s,sizeof(s),1,fp)){

            if(strcmp(s.admissionNo,searchAdmNo)==0 || strcmp(s.phone,searchAdmNo)==0){

                sprintf(resultLines[resultCount],
                        "%s | %s | %s | %s | %s | %s | Active",
						s.admissionNo,
						s.name,
						s.email,
						s.phone,
						s.className,
						s.batch);

                resultCount++;
            }
        }
        fclose(fp);
    }

    // -------- Search Deleted Records --------
	showRestoreButton = 0;	
    FILE *del = fopen("deleted.dat","rb");
    if(del){
        while(fread(&s,sizeof(s),1,del)){

            if(strcmp(s.admissionNo,searchAdmNo)==0 || strcmp(s.phone,searchAdmNo)==0){

			    sprintf(resultLines[resultCount],
			            "%s | %s | %s | %s | %s | %s | Left: %s-%s-%s",
			            s.admissionNo,
			            s.name,
			            s.email,
			            s.phone,
			            s.className,
			            s.batch,
			            s.leaveDay,
			            s.leaveDate,
			            s.leaveYear);

			    restoreStudent = s;      // store for restore
			    showRestoreButton = 1;

			    resultCount++;
			}
        }
        fclose(del);
    }

    if(resultCount==0)
        strcpy(statusMsg,"Record Not Found!");
    else
        statusMsg[0]=0;
}

void loadAllRecords(){

    resultCount = 0;

    FILE *fp = fopen("records.dat","rb");
    struct Student s;

    if(!fp){
        strcpy(statusMsg,"No Records Found!");
        return;
    }

    while(fread(&s,sizeof(s),1,fp)){

        sprintf(resultLines[resultCount],
                "%s | %s | %s | %s | %s | %s",
                s.admissionNo,
                s.name,
                s.email,
                s.phone,
                s.className,
                s.batch);

        resultCount++;

        if(resultCount >= 50)
            break;
    }

    fclose(fp);
}

void deleteRecord(){

    FILE *fp = fopen("records.dat","rb");
    FILE *temp = fopen("temp.dat","wb");
    FILE *del = fopen("deleted.dat","ab");

    if(!fp || !temp || !del){
        strcpy(statusMsg,"File Error!");
        return;
    }

    struct Student s;
    int found = 0;

    while(fread(&s,sizeof(s),1,fp)){

        if(strcmp(s.admissionNo,searchAdmNo)==0 || strcmp(s.phone,searchAdmNo)==0){

            // Get current system date
            time_t t = time(NULL);
            struct tm *tm_info = localtime(&t);

            sprintf(s.leaveDay, "%02d", tm_info->tm_mday);
            sprintf(s.leaveDate,"%02d", tm_info->tm_mon + 1);
            sprintf(s.leaveYear,"%04d", tm_info->tm_year + 1900);

            s.isDeleted = 1;

            // Write ONLY to deleted file
            fwrite(&s,sizeof(s),1,del);

            found = 1;
        }
        else{
            // Keep other records in main file
            fwrite(&s,sizeof(s),1,temp);
        }
    }

    fclose(fp);
    fclose(temp);
    fclose(del);

    // Replace main file with updated file
    remove("records.dat");
    rename("temp.dat","records.dat");

    if(found)
        strcpy(statusMsg,"Record Moved to Deleted File!");
    else
        strcpy(statusMsg,"Record Not Found!");
}

void loadRecordForEdit(){
    FILE *fp=fopen("records.dat","rb");
    if(!fp) return;

    struct Student s;
    editLoaded=0;

    while(fread(&s,sizeof(s),1,fp)){
        if(strcmp(s.admissionNo,searchAdmNo)==0 || strcmp(s.phone,searchAdmNo)==0){
            editStudent=s;
            editLoaded=1;
            break;
        }
    }

    fclose(fp);
}

void saveEditedRecord(){

    FILE *fp = fopen("records.dat","rb");
    FILE *temp = fopen("temp.dat","wb");

    if(!fp || !temp){
        strcpy(statusMsg,"File Error!");
        return;
    }

    struct Student s;
    int updated = 0;

    while(fread(&s,sizeof(s),1,fp)){

        if(strcmp(s.admissionNo, editStudent.admissionNo) == 0){
            fwrite(&editStudent,sizeof(editStudent),1,temp);
            updated = 1;
        }
        else{
            fwrite(&s,sizeof(s),1,temp);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("records.dat");
    rename("temp.dat","records.dat");

    if(updated)
        strcpy(statusMsg,"Record Updated Successfully!");
    else
        strcpy(statusMsg,"Update Failed!");
}

void drawRecordsButton(){
    box(20,20,170,60);
    drawText(65,35,"RECORDS");

    if(recordMenu){
        box(20,60,170,230);
        drawText(45,70,"Create");
        drawText(45,100,"Find");
        drawText(45,130,"Delete");
        drawText(45,160,"Edit");
        drawText(45,190,"All");
    }
}

void allRecordsPage(){

    cleardevice();
    setcolor(BLACK);

    drawText(500,120,"ALL RECORDS");

    int y = 200;

    if(resultCount==0){
        drawText(450,250,"No Records Found");
    }
    else{

        for(int i=0;i<resultCount;i++){
            drawText(80,y,resultLines[i]);
            y += 30;
        }
    }

    box(820,150,920,180);
    drawText(850,160,"BACK");

    drawRecordsButton();
}

void drawFeesButton(){
    box(200,20,350,60);
    drawText(255,35,"FEES");

    if(feesMenu){
        box(200,60,350,190);
		drawText(230,75,"Add Record");
		drawText(230,110,"Check Record");
		drawText(230,145,"Remaining");
    }
}

void restoreRecord(){

    FILE *del = fopen("deleted.dat","rb");
    FILE *temp = fopen("temp.dat","wb");
    FILE *rec = fopen("records.dat","ab");

    if(!del || !temp || !rec){
        strcpy(statusMsg,"File Error!");
        return;
    }

    struct Student s;

    while(fread(&s,sizeof(s),1,del)){

        if(strcmp(s.admissionNo,restoreStudent.admissionNo)==0){

            // Reset leave details
            s.leaveDay[0]=0;
            s.leaveDate[0]=0;
            s.leaveYear[0]=0;
            s.isDeleted=0;

            fwrite(&s,sizeof(s),1,rec);
        }
        else{
            fwrite(&s,sizeof(s),1,temp);
        }
    }

    fclose(del);
    fclose(temp);
    fclose(rec);

    remove("deleted.dat");
    rename("temp.dat","deleted.dat");

    strcpy(statusMsg,"Record Restored!");
    showRestoreButton=0;
}

void welcome() {
    cleardevice();
    setcolor(BLACK);

    // ===== LOGO =====
    int logoWidth = 700;   // width in pixels
    int logoHeight = 700;  // height in pixels
    int x1 = (getmaxx() - logoWidth) / 2;  // center horizontally
    int y1 = 50;                            // distance from top
    int x2 = x1 + logoWidth;
    int y2 = y1 + logoHeight;

    readimagefile("intro.jpg", x1, y1, x2, y2);
    drawRecordsButton();
    drawFeesButton();  
    box(380,20,530,60);
	drawText(420,35,"QUERY");
	
	if(queryMenu){
	    box(380,60,530,150);
	    drawText(400,75,"New Query");
	    drawText(400,110,"Check Query");
	}
}

void createPage(){
    cleardevice();
    setcolor(BLACK);
    generateAdmissionNo();

    int baseY=200;
    int adBaseY=baseY+230;

    drawText(650,150,"Admission No:");
    drawText(780,150,admissionNo);

    drawText(80,baseY,"Full Name");
    inputBox(200,baseY-5,480,baseY+25, activeBox==1);
    drawText(210,baseY+5,nameTxt);

    drawText(80,baseY+50,"Phone No.");
    inputBox(200,baseY+45,350,baseY+75, activeBox==2);
    drawText(210,baseY+55,phoneTxt);

    // EMAIL FIELD
	drawText(80,baseY+100,"Email ID");
	inputBox(200,baseY+95,480,baseY+125, activeBox==3);
	drawText(210,baseY+105,emailTxt);
	
	// CLASS FIELD (shift down)
	drawText(80,baseY+150,"Class");
	inputBox(200,baseY+145,350,baseY+175, activeBox==4);
	drawText(210,baseY+155,classTxt);

    drawText(650,baseY,"Batch");
    inputBox(750,baseY-5,1050,baseY+25, activeBox==8);
    drawText(760,baseY+5,batchTxt);
    
    drawText(80,adBaseY+40,"Date");
    box(120,adBaseY+35,170,adBaseY+65);
    drawText(130,adBaseY+45,admDay);

    drawText(200,adBaseY+40,"Month");
    box(250,adBaseY+35,300,adBaseY+65);
    drawText(260,adBaseY+45,admDate);

    drawText(330,adBaseY+40,"Year");
    box(380,adBaseY+35,460,adBaseY+65);
    drawText(390,adBaseY+45,admYear);

    drawText(80,adBaseY,"Date of Admission");

    box(120,adBaseY+35,170,adBaseY+65);
    drawText(130,adBaseY+45,admDay);

    box(250,adBaseY+35,300,adBaseY+65);
    drawText(260,adBaseY+45,admDate);

    box(380,adBaseY+35,460,adBaseY+65);
    drawText(390,adBaseY+45,admYear);

    box(520,adBaseY+35,620,adBaseY+65);
    drawText(550,adBaseY+45,"BACK");

    box(640,adBaseY+35,760,adBaseY+65);
    drawText(670,adBaseY+45,"SUBMIT");

    drawText(500,650,statusMsg);

    drawRecordsButton();
}

void viewPage(){
    cleardevice();
    setcolor(BLACK);

    drawText(500,120,"VIEW RECORDS");

    drawText(130,200,"Enter Admission No:/Ph. no.");
    box(350,195,650,225);
    drawText(360,205,searchAdmNo);

    box(700,195,800,225);
    drawText(720,205,"SEARCH");

    box(820,195,920,225);
    drawText(850,205,"BACK");
    
    if(showRestoreButton){
	    box(940,195,1060,225);
	    drawText(965,205,"RESTORE");
	}

    int y=260;

    if(resultCount==0)
        drawText(450,300,"No Matching Records Found");
    else{
        for(int i=0;i<resultCount;i++){
            drawText(80,y,resultLines[i]);
            y+=30;
        }
    }

    drawRecordsButton();
}

void deletePage(){
    cleardevice();
    setcolor(BLACK);

    drawText(500,120,"DELETE RECORD");

    drawText(130,200,"Enter Admission No:/ Ph no.");
    box(350,195,650,225);
    drawText(360,205,searchAdmNo);

    box(700,195,800,225);
    drawText(720,205,"DELETE");

    box(820,195,920,225);
    drawText(850,205,"BACK");

    drawText(500,260,statusMsg);

    drawRecordsButton();
}

void editPage(){

    cleardevice();
    setcolor(BLACK);

    drawText(500,120,"EDIT RECORD");

    // Search Section
    drawText(130,200,"Enter Admission No: / Ph. no.");
    box(350,195,650,225);
    drawText(360,205,searchAdmNo);

    box(700,195,800,225);
    drawText(725,205,"LOAD");

    box(820,195,920,225);
    drawText(855,205,"BACK");

    if(editLoaded){

	    int yStart = 280;
	    int y = yStart;
	
	    // -------- NAME --------
	    drawText(200,y,"Name:");
	    inputBox(350,y-5,650,y+25, editBox==1);
	    drawText(360,y+5,editStudent.name);
	
	    y += 60;
	
	    // -------- PHONE --------
	    drawText(200,y,"Phone:");
	    inputBox(350,y-5,650,y+25, editBox==7);
	    drawText(360,y+5,editStudent.phone);
	
	    y += 60;
	    
	    // -------- EMAIL --------
		drawText(200,y,"Email:");
		inputBox(350,y-5,650,y+25, editBox==8);
		drawText(360,y+5,editStudent.email);
		
		y += 60;
	
	    // -------- CLASS --------
	    drawText(200,y,"Class:");
	    inputBox(350,y-5,650,y+25, editBox==2);
	    drawText(360,y+5,editStudent.className);
	
	    y += 60;
	
	    // -------- ADMISSION DATE --------
	    drawText(200,y,"Admission Date:");
	
	    box(350,y-5,400,y+25);   // Day
	    drawText(360,y+5,editStudent.admDay);
	
	    box(420,y-5,470,y+25);   // Month
	    drawText(430,y+5,editStudent.admDate);
	
	    box(490,y-5,580,y+25);   // Year
	    drawText(500,y+5,editStudent.admYear);
	    
	    y += 60;
	    
	    // BATCH
		drawText(200,y,"Batch");	
		inputBox(350,y-5,650,y+25, editBox==6);
		
		setcolor(BLACK);
		drawText(360,y+5,editStudent.batch);
		
		y += 120;
	
	    // -------- SAVE BUTTON --------
	    box(750,y-5,950,y+25);
	    drawText(800,y+5,"SAVE CHANGES");
	}

    drawText(450,620,statusMsg);
    drawRecordsButton();
}

void feesPage(){

    cleardevice();
    setcolor(BLACK);

    drawText(500,120,"ADD FEE RECORD");

    int y = 250;

    // ================= Admission No =================
    drawText(200,y,"Admission No:");
    inputBox(350,y-5,650,y+25, feeActiveBox==1);
    drawText(360,y+5,feeAdmNo);

    // ================= Date of Payment =================
    y += 80;
    drawText(200,365,"Date of Payment:");

    int dateY = 365;   // fixed position for alignment

    // Day
    box(350,dateY-5,400,dateY+25);
    drawText(360,dateY+5,feeDay);

    // Month
    box(420,dateY-5,500,dateY+25);
    drawText(430,dateY+5,feeMonth);

    // Year
    box(520,dateY-5,610,dateY+25);
    drawText(530,dateY+5,feeYear);

    // Month Dropdown
    if(feeMonthMenu){

        box(420,dateY+25,500,dateY+265);

        char months[12][4]={"Jan","Feb","Mar","Apr","May","Jun",
                            "Jul","Aug","Sep","Oct","Nov","Dec"};

        int my = dateY + 35;

        for(int i=0;i<12;i++){
            drawText(430,my,months[i]);
            my += 20;
        }
    }

    // ================= Fees Paid =================
    y = 445;

    drawText(200,y,"Fees Paid:");
    inputBox(350,y-5,500,y+25, feeActiveBox==4);
    drawText(360,y+5,feeAmount);

    // ================= Buttons =================
    box(750,y-5,900,y+25);
    drawText(790,y+5,"SAVE");

    box(920,y-5,1050,y+25);
    drawText(960,y+5,"BACK");

    drawText(450,600,feeStatus);

    drawRecordsButton();
    drawFeesButton();
}

void checkFeesPage(){

    cleardevice();
    setcolor(BLACK);

    drawText(500,120,"CHECK FEE RECORDS");

    int y = 250;

    drawText(200,y,"Month:");
    box(350,y-5,450,y+25);
    drawText(360,y+5,checkMonth);
    // ===== MONTH DROPDOWN =====
	if(checkMonthMenu){
	
	    box(350,y+25,450,y+265);
	
	    char months[12][4]={"Jan","Feb","Mar","Apr","May","Jun",
	                        "Jul","Aug","Sep","Oct","Nov","Dec"};
	
	    int my = y + 35;
	
	    for(int i=0;i<12;i++){
	        drawText(360,my,months[i]);
	        my += 20;
	    }
	}

    drawText(500,y,"Year:");
    box(580,y-5,680,y+25);
    drawText(590,y+5,checkYear);

    box(750,y-5,880,y+25);
    drawText(780,y+5,"SEARCH");

    box(900,y-5,1020,y+25);
    drawText(940,y+5,"BACK");

    int startY = 320;
    int maxVisible = 10;

    for(int i=0;i<maxVisible;i++){
        int index = checkScrollIndex + i;
        if(index >= checkResultCount)
            break;

        drawText(100,startY,checkLines[index]);
        startY += 30;
    }

    if(checkResultCount > 10){
        box(1050,350,1100,380);
        drawText(1065,360,"UP");

        box(1050,400,1100,430);
        drawText(1060,410,"DOWN");
    }

    drawRecordsButton();
    drawFeesButton();
}

void remainingPage(){

    cleardevice();
    setcolor(BLACK);

    drawText(500,120,"REMAINING FEES");

    int y=250;

    drawText(200,y,"Month:");
    box(350,y-5,450,y+25);
    drawText(360,y+5,remainingMonth);

    if(remainingMonthMenu){

        box(350,y+25,450,y+265);

        char months[12][4]={"Jan","Feb","Mar","Apr","May","Jun",
                            "Jul","Aug","Sep","Oct","Nov","Dec"};

        int my=y+35;

        for(int i=0;i<12;i++){
            drawText(360,my,months[i]);
            my+=20;
        }
    }

    drawText(500,y,"Year:");
    box(580,y-5,680,y+25);
    drawText(590,y+5,remainingYear);

    box(750,y-5,880,y+25);
    drawText(780,y+5,"SEARCH");

    box(900,y-5,1020,y+25);
    drawText(940,y+5,"BACK");

    int startY=320;
    int maxVisible=10;

    for(int i=0;i<maxVisible;i++){

        int index=remainingScrollIndex+i;

        if(index>=remainingCount)
            break;

        drawText(100,startY,remainingLines[index]);
        startY+=30;
    }
    if(remainingStatus[0]!=0){
	    drawText(400,350,remainingStatus);
	}

    if(remainingCount>10){

        box(1050,350,1100,380);
        drawText(1065,360,"UP");

        box(1050,400,1100,430);
        drawText(1060,410,"DOWN");
    }

    drawRecordsButton();
    drawFeesButton();
}

void newQueryPage(){

    cleardevice();
    setcolor(BLACK);

    generateQueryNo();

    drawText(500,120,"NEW QUERY");

    drawText(200,200,"Query No:");
    drawText(350,200,queryNo);

    drawText(200,260,"Name:");
    inputBox(350,255,650,285,queryActiveBox==1);
    drawText(360,265,queryName);

    drawText(200,320,"Class:");
    inputBox(350,315,550,345,queryActiveBox==2);
    drawText(360,325,queryClass);

    drawText(200,380,"Phone:");
    inputBox(350,375,550,405,queryActiveBox==3);
    drawText(360,385,queryPhone);
    
    drawText(200,440,"Reference:");
	inputBox(350,435,650,465,queryActiveBox==5);
	drawText(360,445,queryReference);

    // ===== CURRENT MONTH & YEAR AUTO =====
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);

    char *months[12]={"Jan","Feb","Mar","Apr","May","Jun",
                      "Jul","Aug","Sep","Oct","Nov","Dec"};

    strcpy(queryMonth, months[tm_info->tm_mon]);
    sprintf(queryYear,"%d",1900 + tm_info->tm_year);

    // ===== BUTTONS =====
    box(750,435,900,465);
    drawText(790,445,"SAVE");

    box(920,435,1050,465);
    drawText(960,445,"BACK");

    drawText(450,550,queryStatus);
}

void checkQueryPage(){

    cleardevice();
    setcolor(BLACK);

    drawText(500,120,"CHECK QUERIES");

    int y=250;

    drawText(200,y,"Month:");
    box(350,y-5,450,y+25);
    drawText(360,y+5,queryMonth);

    if(queryMonthMenu){

	    box(350,y+25,450,y+265);   // BORDER BOX
	
	    char months[12][4]={"Jan","Feb","Mar","Apr","May","Jun",
	                       "Jul","Aug","Sep","Oct","Nov","Dec"};
	
	    int my=y+35;
	
	    for(int i=0;i<12;i++){
	        drawText(360,my,months[i]);
	        my+=20;
	    }
	}

    drawText(500,y,"Year:");
    inputBox(580,y-5,680,y+25,queryActiveBox==4);
    drawText(590,y+5,queryYear);

    box(750,y-5,880,y+25);
    drawText(780,y+5,"SEARCH");

    box(900,y-5,1020,y+25);
    drawText(940,y+5,"BACK");

    // ===== DISPLAY RESULTS =====
    int startY=320;
    int maxVisible = 10;

    for(int i=0;i<maxVisible;i++){

        int idx = queryScrollIndex + i;

        if(idx >= queryResultCount)
            break;

        drawText(100,startY,queryLines[idx]);
        startY += 30;
    }

    // ===== SCROLL BUTTONS =====
    if(queryResultCount > 10){

        box(1050,350,1100,380);
        drawText(1065,360,"UP");

        box(1050,400,1100,430);
        drawText(1060,410,"DOWN");
    }

    drawText(450,600,queryStatus);
}

void loadRemainingFees(){

    remainingCount=0;
    remainingStatus[0]=0;

    char fileName[30];
    sprintf(fileName,"%s%s.dat",remainingMonth,remainingYear);

    FILE *records=fopen("records.dat","rb");
    FILE *fees=fopen(fileName,"rb");

    struct Student s;
    struct FeeRecord f;

    if(!records){
        strcpy(remainingStatus,"Records file missing!");
        return;
    }

    // If no fee file exists
    if(!fees){
        strcpy(remainingStatus,"No fees for this month paid yet.");
        fclose(records);
        return;
    }

    while(fread(&s,sizeof(s),1,records)){

        int paid=0;

        rewind(fees);

        while(fread(&f,sizeof(f),1,fees)){
            if(strcmp(s.admissionNo,f.admissionNo)==0){
                paid=1;
                break;
            }
        }

        if(!paid){

            sprintf(remainingLines[remainingCount],
                    "%s | %s | %s",
                    s.admissionNo,
                    s.name,
                    s.phone);

            remainingCount++;
        }
    }

    fclose(records);
    fclose(fees);

    // If everyone paid
    if(remainingCount==0){
        strcpy(remainingStatus,"Fees for this month are clear.");
    }

    remainingScrollIndex=0;
}



void handleTyping(char *txt,int maxLen){

    if(!kbhit()) return;

    char ch=getch();
    int changed=0;

    // Backspace
    if(ch==8 && strlen(txt)>0){
        txt[strlen(txt)-1]=0;
        changed=1;
    }

    // Normal characters
    else if(strlen(txt)<maxLen && ch>=32 && ch<=126){
        int len=strlen(txt);
        txt[len]=ch;
        txt[len+1]=0;
        changed=1;
    }

    if(changed){

        if(page==1) createPage();
        else if(page==2) viewPage();
        else if(page==3) deletePage();
        else if(page==4) editPage();
        else if(page==5) feesPage();
        else if(page==6) checkFeesPage();      // ? FIX
        else if(page==7) remainingPage();      // ? FIX
        else if(page==9) newQueryPage();       // ? FIX
        else if(page==10) checkQueryPage();    // ? FIX
    }
}

int getStudentName(char admNo[], char foundName[])
{
    FILE *fp = fopen("records.dat","rb");
    struct Student s;

    if(!fp)
        return 0;

    while(fread(&s,sizeof(s),1,fp))
    {
        if(strcmp(s.admissionNo, admNo) == 0)
        {
            strcpy(foundName, s.name);
            fclose(fp);
            return 1;   // Found
        }
    }

    fclose(fp);
    return 0;   // Not Found
}

void sendReceiptEmail(const char* recipientEmail)
{
    CURL *curl;
    CURLcode res;

    struct curl_slist *recipients = NULL;
    struct curl_slist *headers = NULL;
    curl_mime *mime;
    curl_mimepart *part;

    curl = curl_easy_init();
    if(!curl) return;

    // ===== Gmail Login =====
    curl_easy_setopt(curl, CURLOPT_USERNAME, "compution.kolkata@gmail.com");
    curl_easy_setopt(curl, CURLOPT_PASSWORD, "pvlg wxyj hcpk xzip");

    // ===== SMTP Server =====
    curl_easy_setopt(curl, CURLOPT_URL, "smtp://smtp.gmail.com:587");
    curl_easy_setopt(curl, CURLOPT_USE_SSL, (long)CURLUSESSL_TRY);

    // ===== Fix SSL certificate issue (Windows) =====
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);

    // ===== Sender =====
    curl_easy_setopt(curl, CURLOPT_MAIL_FROM, "<compution.kolkata@gmail.com>");

    // ===== Recipient =====
    recipients = curl_slist_append(recipients, recipientEmail);
    curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);

    // ===== Email Headers =====
    headers = curl_slist_append(headers, "Subject: Fee Receipt");
    headers = curl_slist_append(headers, "From: Compution <compution.kolkata@gmail.com>");
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

    // ===== Create MIME Message =====
    mime = curl_mime_init(curl);

    // ----- Email Body -----
    part = curl_mime_addpart(mime);
    curl_mime_data(part,
        "Dear Student,\n\nYour fee receipt is attached.\n\nRegards,\nCompution",
        CURL_ZERO_TERMINATED);

    // ----- Attachment -----
    part = curl_mime_addpart(mime);
    curl_mime_filedata(part, "Receipt.pdf");
    curl_mime_filename(part, "Receipt.pdf");
    curl_mime_type(part, "application/pdf");
    curl_mime_encoder(part, "base64");   // VERY IMPORTANT

    curl_easy_setopt(curl, CURLOPT_MIMEPOST, mime);

    // ===== Send Email =====
    res = curl_easy_perform(curl);

    if(res != CURLE_OK)
        printf("Email Error: %s\n", curl_easy_strerror(res));
    else
        printf("Email Sent Successfully!\n");

    // ===== Cleanup =====
    curl_slist_free_all(recipients);
    curl_slist_free_all(headers);
    curl_mime_free(mime);
    curl_easy_cleanup(curl);
}

void generateReceiptPDF(const char admNo[], const char name[],
                        const char day[], const char month[], const char year[])
{
    HPDF_Doc pdf;
    HPDF_Page page;
    HPDF_Font font;

    pdf = HPDF_New(NULL,NULL);
    if(!pdf) return;

    page = HPDF_AddPage(pdf);
    HPDF_Page_SetSize(page,HPDF_PAGE_SIZE_A4,HPDF_PAGE_PORTRAIT);

    float pageWidth  = HPDF_Page_GetWidth(page);
    float pageHeight = HPDF_Page_GetHeight(page);

    font = HPDF_GetFont(pdf,"Helvetica",NULL);

    /* ===== SAFE BORDER ===== */
    HPDF_Page_SetLineWidth(page,1);
    HPDF_Page_Rectangle(page,40,40,pageWidth-80,pageHeight-80);
    HPDF_Page_Stroke(page);

    /* ===== LOGO (FIXED SIZE) ===== */
    HPDF_Image logo = HPDF_LoadJpegImageFromFile(pdf,"logo.jpg");
    if(logo){
        HPDF_Page_DrawImage(page,logo,(pageWidth/2)-50,pageHeight-160,100,100);
    }

    /* ===== HEADER (SHIFTED DOWN) ===== */
    HPDF_Page_SetFontAndSize(page,font,18);

    HPDF_Page_BeginText(page);
    HPDF_Page_TextOut(page,(pageWidth/2)-110,pageHeight-210,"STUDENT MANAGEMENT SYSTEM");
    HPDF_Page_EndText(page);

    /* ===== LINE UNDER HEADER ===== */
    HPDF_Page_MoveTo(page,80,pageHeight-225);
    HPDF_Page_LineTo(page,pageWidth-80,pageHeight-225);
    HPDF_Page_Stroke(page);

    /* ===== TITLE ===== */
    HPDF_Page_SetFontAndSize(page,font,20);

    HPDF_Page_BeginText(page);
    HPDF_Page_TextOut(page,(pageWidth/2)-70,pageHeight-270,"MONEY RECEIPT");
    HPDF_Page_EndText(page);

    /* ===== RECEIPT DETAILS ===== */
    HPDF_Page_SetFontAndSize(page,font,14);

    float y = pageHeight-350;
    char line[200];

    sprintf(line,"ADMISSION NO : %s",admNo);
    HPDF_Page_BeginText(page);
    HPDF_Page_TextOut(page,120,y,line);
    HPDF_Page_EndText(page);

    y -= 50;

    sprintf(line,"DATE : %s-%s-%s",day,month,year);
    HPDF_Page_BeginText(page);
    HPDF_Page_TextOut(page,120,y,line);
    HPDF_Page_EndText(page);

    y -= 50;

    sprintf(line,"NAME : %s",name);
    HPDF_Page_BeginText(page);
    HPDF_Page_TextOut(page,120,y,line);
    HPDF_Page_EndText(page);

    y -= 50;

    HPDF_Page_BeginText(page);
    HPDF_Page_TextOut(page,120,y,"FEES STATUS : PAID");
    HPDF_Page_EndText(page);

    /* ===== FOOTER ===== */
    HPDF_Page_SetFontAndSize(page,font,10);

    HPDF_Page_BeginText(page);
    HPDF_Page_TextOut(page,(pageWidth/2)-80,60,"Computer Generated Receipt");
    HPDF_Page_EndText(page);

    HPDF_SaveToFile(pdf,"Receipt.pdf");

    HPDF_Free(pdf);
}

void saveFeeRecord(){

    if(strlen(feeAdmNo)==0 || strlen(feeDay)==0 ||
	   strlen(feeMonth)==0 || strlen(feeYear)==0 ||
	   strlen(feeAmount)==0){
	    strcpy(feeStatus,"Fill All Fields!");
	    return;
	}

    char studentName[50];

    // ?? CHECK IF ADMISSION EXISTS
    if(!getStudentName(feeAdmNo, studentName)){
        strcpy(feeStatus,"Invalid Admission No!");
        return;
    }

    char fileName[30];
    sprintf(fileName,"%s%s.dat",feeMonth,feeYear);

    FILE *fp = fopen(fileName,"ab");
    if(!fp){
        strcpy(feeStatus,"File Error!");
        return;
    }

    struct FeeRecord f;

    strcpy(f.admissionNo,feeAdmNo);
    strcpy(f.name, studentName);      // STORE NAME ALSO
    strcpy(f.payDay,feeDay);
    strcpy(f.payMonth,feeMonth);
    strcpy(f.payYear,feeYear);
	
	strcpy(f.feesPaid, feeAmount);
    fwrite(&f,sizeof(f),1,fp);
    fclose(fp);

    strcpy(feeStatus,"Fee Record Saved!");
	generateReceiptPDF(feeAdmNo, studentName,
                   feeDay, feeMonth, feeYear);
    char studentEmail[60] = "";

	FILE *fp2 = fopen("records.dat","rb");
	struct Student s;
	
	if(fp2){
	    while(fread(&s,sizeof(s),1,fp2)){
	        if(strcmp(s.admissionNo, feeAdmNo)==0){
	            strcpy(studentEmail, s.email);
	            break;
	        }
	    }
	    fclose(fp2);
	}
	
	if(strlen(studentEmail) > 0){
		Sleep(500);
	    sendReceiptEmail(studentEmail);
	}
    feeAdmNo[0]=feeDay[0]=feeMonth[0]=feeYear[0]=feeAmount[0]=0;
}

void loadFeeRecords(){

    checkResultCount = 0;
    feeStatus[0] = 0;

    char fileName[30];
    sprintf(fileName,"%s%s.dat",checkMonth,checkYear);

    FILE *fp = fopen(fileName,"rb");
    if(!fp){
        strcpy(feeStatus,"No Records Found!");
        return;
    }

    struct FeeRecord f;

    while(fread(&f,sizeof(f),1,fp) && checkResultCount < 500){

        sprintf(checkLines[checkResultCount],
		        "%s | %s | %s | Rs.%s",
		        f.admissionNo,
		        f.name,
		        f.payDay,
		        f.feesPaid);

        checkResultCount++;
    }

    fclose(fp);
    checkScrollIndex = 0;
}

int main(){

    initwindow(1530,900,"Student Record System");
    setbkcolor(WHITE);
    cleardevice();
    setcolor(BLACK);

    welcome();

    int x,y;

    while(1){

        // ================= TYPING =================

        if(page==1){
            if(activeBox==1) handleTyping(nameTxt,48);
			else if(activeBox==2) handleTyping(phoneTxt,18);
			else if(activeBox==3) handleTyping(emailTxt,58);   // ? NEW
			else if(activeBox==4) handleTyping(classTxt,18);
			else if(activeBox==5) handleTyping(admDay,4);
			else if(activeBox==6) handleTyping(admDate,4);
			else if(activeBox==7) handleTyping(admYear,5);
			else if(activeBox==8) handleTyping(batchTxt,38);
        }

        if((page==2 || page==3 || page==4) && searchActive)
            handleTyping(searchAdmNo,18);

        if(page==4 && editLoaded){
		    if(editBox==1) handleTyping(editStudent.name,48);
		    else if(editBox==7) handleTyping(editStudent.phone,18);
		    else if(editBox==8) handleTyping(editStudent.email,58);   // ? ADD THIS
		    else if(editBox==2) handleTyping(editStudent.className,18);
		    else if(editBox==3) handleTyping(editStudent.admDay,4);
		    else if(editBox==4) handleTyping(editStudent.admDate,4);
		    else if(editBox==5) handleTyping(editStudent.admYear,5);
		    else if(editBox==6) handleTyping(editStudent.batch,38);
		}

        if(page==5){
		    if(feeActiveBox==1) handleTyping(feeAdmNo,18);
		    else if(feeActiveBox==2) handleTyping(feeDay,4);
		    else if(feeActiveBox==3) handleTyping(feeMonth,3);
		    else if(feeActiveBox==5) handleTyping(feeYear,5);
		    else if(feeActiveBox==4) handleTyping(feeAmount,18);
		}
        if(page==6){
		    if(checkActiveBox==1){
		        int before = strlen(checkYear);
		        handleTyping(checkYear,5);
		
		        if(strlen(checkYear) != before)
		            checkFeesPage();
		    }
		}
		// Remaining
		if(page==7){

		    if(remainingActiveBox==1){
		        int before = strlen(remainingYear);
		        handleTyping(remainingYear,5);
		
		        if(strlen(remainingYear)!=before)
		            remainingPage();
		    }
		}
		// ===== QUERY TYPING =====
		if(page==9){
		    if(queryActiveBox==1) handleTyping(queryName,48);
		    else if(queryActiveBox==2) handleTyping(queryClass,18);
		    else if(queryActiveBox==3) handleTyping(queryPhone,18);
		    else if(queryActiveBox==4) handleTyping(queryYear,5);
		    else if(queryActiveBox==5) handleTyping(queryReference,48);  // ? NEW
		}
		
		if(page==10){
		    if(queryActiveBox==4){
		        int before = strlen(queryYear);
		        handleTyping(queryYear,5);
		
		        if(strlen(queryYear)!=before)
		            checkQueryPage();
		    }
		}
        // ================= MOUSE =================

        if(ismouseclick(WM_LBUTTONDOWN)){
            getmouseclick(WM_LBUTTONDOWN,x,y);

            int baseY=200;
            int adBaseY=baseY+170;

            // ===== TOP BUTTONS =====

            if(x>20&&x<170&&y>20&&y<60){
                recordMenu=!recordMenu;
                feesMenu=0;
                welcome();
                continue;
            }

            if(x>200&&x<350&&y>20&&y<60){
                feesMenu=!feesMenu;
                recordMenu=0;
                welcome();
                continue;
            }

            // ===== RECORD DROPDOWN =====

            if(recordMenu){

                if(x>20&&x<170&&y>60&&y<90){
                    page=1; recordMenu=0;
                    createPage(); continue;
                }

                if(x>20&&x<170&&y>90&&y<120){
                    page=2; recordMenu=0;
                    resultCount=0;
                    searchAdmNo[0]=0;
                    viewPage(); continue;
                }

                if(x>20&&x<170&&y>120&&y<150){
                    page=3; recordMenu=0;
                    searchAdmNo[0]=0;
                    deletePage(); continue;
                }

                if(x>20&&x<170&&y>150&&y<180){
                    page=4; recordMenu=0;
                    searchAdmNo[0]=0;
                    editLoaded=0;
                    editPage(); continue;
                }
                if(x>20&&x<170&&y>180&&y<210){
				    page=8;
				    recordMenu=0;
				    loadAllRecords();
				    allRecordsPage();
				    continue;
				}
            }

            // ===== FEES DROPDOWN =====

            if(feesMenu){

			    // Add Record
			    if(x>200&&x<350&&y>60&&y<90){
			        page=5;
			        feesMenu=0;
			        feeAdmNo[0]=0;
			        feeDay[0]=0;
			        feeMonth[0]=0;
			        feeYear[0]=0;
			        feeActiveBox=0;
			        feeMonthMenu=0;
			        feesPage();
			        continue;
			    }
			
			    // Check Record  (NEW)
			    if(x>200&&x<350&&y>90&&y<120){
			        page=6;
			        feesMenu=0;
			        checkMonth[0]=0;
			        checkYear[0]=0;
			        checkResultCount=0;
			        checkScrollIndex=0;
			        checkFeesPage();
			        continue;
			    }
			    // Remaining Fees
				if(x>200&&x<350&&y>120&&y<150){
				    page=7;
				    feesMenu=0;
				    remainingMonth[0]=0;
				    remainingYear[0]=0;
				    remainingCount=0;
				    remainingScrollIndex=0;
				    remainingPage();
				    continue;
				}
			}
			if(x>380&&x<530&&y>20&&y<60){
			    queryMenu=!queryMenu;
			    recordMenu=feesMenu=0;
			    welcome();
			    continue;
			}
			if(queryMenu){

			    if(x>380&&x<530&&y>60&&y<90){
			        page=9;
			        queryMenu=0;
			        newQueryPage();
			        continue;
			    }
			
			    if(x>380&&x<530&&y>90&&y<120){
			        page=10;
			        queryMenu=0;
			        checkQueryPage();
			        continue;
			    }
			}

            // ===================================================
            // PAGE SPECIFIC CONTROLS
            // ===================================================

            // ---------- CREATE ----------
			if(page==1){

			    int baseY = 200;
			    int adBaseY = baseY + 230;
			
			    // NAME
			    if(x>200 && x<480 && y>baseY-5 && y<baseY+25)
			        activeBox = 1;
			
			    // PHONE
			    else if(x>200 && x<350 && y>baseY+45 && y<baseY+75)
			        activeBox = 2;
			
			    // EMAIL
			    else if(x>200 && x<480 && y>baseY+95 && y<baseY+125)
			        activeBox = 3;
			
			    // CLASS
			    else if(x>200 && x<350 && y>baseY+145 && y<baseY+175)
			        activeBox = 4;
			
			    // BATCH
				else if(x>750 && x<1050 && y>baseY-5 && y<baseY+25){
				    activeBox = 8;
				}
			
			    // ADMISSION DAY
			    else if(x>120 && x<170 && y>adBaseY+35 && y<adBaseY+65)
			        activeBox = 5;
			
			    // ADMISSION MONTH
			    else if(x>250 && x<300 && y>adBaseY+35 && y<adBaseY+65)
			        activeBox = 6;
			
			    // ADMISSION YEAR
			    else if(x>380 && x<460 && y>adBaseY+35 && y<adBaseY+65)
			        activeBox = 7;
			
			    // BACK
			    else if(x>520 && x<620 && y>adBaseY+35 && y<adBaseY+65){
			        page = 0;
			        welcome();
			        continue;
			    }
			
			    // SUBMIT
			    else if(x>640 && x<760 && y>adBaseY+35 && y<adBaseY+65)
			        saveRecord();
			
			    createPage();
			}

            // ---------- VIEW ----------
            else if(page==2){

                if(x>350&&x<650&&y>195&&y<225)
                    searchActive=1;
                else
                    searchActive=0;

                if(x>700&&x<800&&y>195&&y<225)
                    performSearch();

                if(x>820&&x<920&&y>195&&y<225){
                    page=0;
                    welcome();
                    continue;
                }
                // RESTORE BUTTON
				if(showRestoreButton && x>940 && x<1060 && y>195 && y<225){
				    restoreRecord();
				}

                viewPage();
            }

            // ---------- DELETE ----------
            else if(page==3){

                if(x>350&&x<650&&y>195&&y<225)
                    searchActive=1;
                else
                    searchActive=0;

                if(x>700&&x<800&&y>195&&y<225)
                    deleteRecord();

                if(x>820&&x<920&&y>195&&y<225){
                    page=0;
                    welcome();
                    continue;
                }

                deletePage();
            }

            // ---------- EDIT ----------
			else if(page==4){
			
			    int yStart = 280;
			
			    // ================= SEARCH SECTION =================
			
			    // Click Search Box
			    if(x>350 && x<650 && y>195 && y<225){
			        searchActive = 1;
			        editBox = 0;
			    }
			
			    // LOAD Button
			    else if(x>700 && x<800 && y>195 && y<225){
			
			        loadRecordForEdit();
			
			        if(editLoaded)
			            strcpy(statusMsg,"Record Loaded!");
			        else
			            strcpy(statusMsg,"Record Not Found!");
			
			        searchActive = 0;
			        editBox = 0;
			    }
			
			    // BACK Button
			    else if(x>820 && x<920 && y>195 && y<225){
			        page = 0;
			        editLoaded = 0;
			        searchActive = 0;
			        editBox = 0;
			        welcome();
			        continue;
			    }
			
			    // ================= EDIT FIELDS =================
			    else if(editLoaded){
			
			        int rowY = 280;
					editBox = 0;
					
					// NAME
					if(x>350 && x<650 && y>rowY-5 && y<rowY+25){
					    editBox=1;
					    searchActive=0;
					}
					rowY += 60;
					
					// PHONE
					if(x>350 && x<650 && y>rowY-5 && y<rowY+25){
					    editBox=7;   // NEW NUMBER FOR PHONE
					    searchActive=0;
					}
					rowY += 60;
					
					// EMAIL
					if(x>350 && x<650 && y>rowY-5 && y<rowY+25){
					    editBox=8;
					    searchActive=0;
					}
					rowY += 60;
					
					// CLASS
					if(x>350 && x<650 && y>rowY-5 && y<rowY+25){
					    editBox=2;
					    searchActive=0;
					}
					rowY += 60;
					
					// DATE
					if(x>350 && x<400 && y>rowY-5 && y<rowY+25){
					    editBox=3;
					    searchActive=0;
					}
					if(x>420 && x<470 && y>rowY-5 && y<rowY+25){
					    editBox=4;
					    searchActive=0;
					}
					if(x>490 && x<580 && y>rowY-5 && y<rowY+25){
					    editBox=5;
					    searchActive=0;
					}
					
					rowY += 60;
					// BATCH
					if(x>350 && x<650 && y>rowY-5 && y<rowY+25){
					    editBox = 6;
					    searchActive = 0;
					}
					rowY += 120;   // VERY IMPORTANT
			
			        // -------- SAVE BUTTON --------
					if(x>750 && x<950 && y>rowY-5 && y<rowY+25){
					    saveEditedRecord();
					    editBox = 0;
					}
			    }
			
			    editPage();
			}

            // ---------- FEES ----------
			if(page==5){

			    // Admission
			    if(x>350 && x<650 && y>245 && y<275)
			        feeActiveBox = 1;
			
			    // Day
			    else if(x>350 && x<400 && y>360 && y<390)
			        feeActiveBox = 2;
			
			    // Month (toggle dropdown)
			    else if(x>420 && x<500 && y>360 && y<390){
			        feeMonthMenu = !feeMonthMenu;
			        feeActiveBox = 0;
			    }
			
			    // Year
			    else if(x>520 && x<610 && y>360 && y<390)
			        feeActiveBox = 5;
			
			    // Fees Paid
			    else if(x>350 && x<500 && y>440 && y<470)
			        feeActiveBox = 4;
			
			    // SAVE
			    else if(x>750 && x<900 && y>440 && y<470)
			        saveFeeRecord();
			
			    // BACK
			    else if(x>920 && x<1050 && y>440 && y<470){
			        page = 0;
			        welcome();
			        continue;
			    }
			
			    // ===== Month Selection =====
			    if(feeMonthMenu){
			
			        char months[12][4]={"Jan","Feb","Mar","Apr","May","Jun",
			                            "Jul","Aug","Sep","Oct","Nov","Dec"};
			
			        int listStartY = 400;  // 365 + 35
			
			        for(int i=0;i<12;i++){
			
			            int top = listStartY + (i*20);
			            int bottom = top + 20;
			
			            if(x>420 && x<500 && y>top && y<bottom){
			                strcpy(feeMonth,months[i]);
			                feeMonthMenu = 0;
			                break;
			            }
			        }
			    }
			
			    feesPage();
			}
            // ---------- CHECK FEES ----------
			else if(page==6){

			    int yStart = 250;
			
			    checkActiveBox = 0;
			
			    // Month
			    if(x>350 && x<450 && y>yStart-5 && y<yStart+25){
			        checkMonthMenu = !checkMonthMenu;
			    }
			
			    // Year
			    else if(x>580 && x<680 && y>yStart-5 && y<yStart+25){
			        checkActiveBox = 1;
			        checkMonthMenu = 0;
			    }
			
			    // SEARCH
			    else if(x>750 && x<880 && y>yStart-5 && y<yStart+25)
			        loadFeeRecords();
			
			    // BACK
			    else if(x>900 && x<1020 && y>yStart-5 && y<yStart+25){
			        page=0;
			        welcome();
			        continue;
			    }
			
			    // ===== Month Selection =====
			    if(checkMonthMenu){
			
			        char months[12][4]={"Jan","Feb","Mar","Apr","May","Jun",
			                            "Jul","Aug","Sep","Oct","Nov","Dec"};
			
			        int listStartY = yStart+35;
			
			        for(int i=0;i<12;i++){
			
			            int top = listStartY + (i*20);
			            int bottom = top + 20;
			
			            if(x>350 && x<450 && y>top && y<bottom){
			                strcpy(checkMonth,months[i]);
			                checkMonthMenu=0;
			                break;
			            }
			        }
			    }
				
				// ===== SCROLL UP =====
				if(x>1050 && x<1100 && y>350 && y<380){
				    if(checkScrollIndex > 0)
				        checkScrollIndex--;
				}
				
				// ===== SCROLL DOWN =====
				if(x>1050 && x<1100 && y>400 && y<430){
				    if(checkScrollIndex + 10 < checkResultCount)
				        checkScrollIndex++;
				}
			    checkFeesPage();
			}
			else if(page==7){

			    int yStart=250;
			
			    remainingActiveBox=0;
			
			    // Month
			    if(x>350 && x<450 && y>yStart-5 && y<yStart+25){
			        remainingMonthMenu=!remainingMonthMenu;
			    }
			
			    // Year
			    else if(x>580 && x<680 && y>yStart-5 && y<yStart+25){
			        remainingActiveBox=1;
			        remainingMonthMenu=0;
			    }
			
			    // SEARCH
			    else if(x>750 && x<880 && y>yStart-5 && y<yStart+25){
			        loadRemainingFees();
			    }
			
			    // BACK
			    else if(x>900 && x<1020 && y>yStart-5 && y<yStart+25){
			        page=0;
			        welcome();
			        continue;
			    }
			
			    // Month Selection
			    if(remainingMonthMenu){
			
			        char months[12][4]={"Jan","Feb","Mar","Apr","May","Jun",
			                            "Jul","Aug","Sep","Oct","Nov","Dec"};
			
			        int listStartY=yStart+35;
			
			        for(int i=0;i<12;i++){
			
			            int top=listStartY+(i*20);
			            int bottom=top+20;
			
			            if(x>350 && x<450 && y>top && y<bottom){
			                strcpy(remainingMonth,months[i]);
			                remainingMonthMenu=0;
			                break;
			            }
			        }
			    }
			
			    // Scroll UP
			    if(x>1050 && x<1100 && y>350 && y<380){
			        if(remainingScrollIndex>0)
			            remainingScrollIndex--;
			    }
			
			    // Scroll DOWN
			    if(x>1050 && x<1100 && y>400 && y<430){
			        if(remainingScrollIndex+10<remainingCount)
			            remainingScrollIndex++;
			    }
			
			    remainingPage();
			}
			else if(page==8){

			    if(x>820 && x<920 && y>150 && y<180){
			        page=0;
			        welcome();
			        continue;
			    }
			
			    allRecordsPage();
			}
			// ===== NEW QUERY =====
			else if(page==9){
			
			    if(x>350&&x<650&&y>255&&y<285) queryActiveBox=1;
			    else if(x>350&&x<550&&y>315&&y<345) queryActiveBox=2;
			    else if(x>350&&x<550&&y>375&&y<405) queryActiveBox=3;
			    else if(x>580&&x<680&&y>435&&y<465) queryActiveBox=4;
			    else if(x>350 && x<650 && y>435 && y<465) queryActiveBox=5;
			
			    else if(x>350&&x<450&&y>435&&y<465){
			        queryMonthMenu=!queryMonthMenu;
			    }
			
			    else if(x>750&&x<900&&y>435&&y<465)
			        saveQuery();
			
			    else if(x>920&&x<1050&&y>435&&y<465){
			        page=0;
			        welcome();
			        continue;
			    }
			
			    newQueryPage();
			}
			else if(page==10){

			    int yStart = 250;
			
			    queryActiveBox = 0;
			
			    // Month dropdown toggle
			    if(x>350 && x<450 && y>yStart-5 && y<yStart+25){
			        queryMonthMenu = !queryMonthMenu;
			    }
			
			    // Year typing
			    else if(x>580 && x<680 && y>yStart-5 && y<yStart+25){
			        queryActiveBox = 4;
			        queryMonthMenu = 0;
			    }
			
			    // SEARCH
			    else if(x>750 && x<880 && y>yStart-5 && y<yStart+25){
			        loadQueries();
			    }
			
			    // BACK
			    else if(x>900 && x<1020 && y>yStart-5 && y<yStart+25){
			        page=0;
			        welcome();
			        continue;
			    }
			
			    // ===== MONTH SELECTION =====
			    if(queryMonthMenu){
			
			        char months[12][4]={"Jan","Feb","Mar","Apr","May","Jun",
			                           "Jul","Aug","Sep","Oct","Nov","Dec"};
			
			        int listStartY = yStart + 35;
			
			        for(int i=0;i<12;i++){
			
			            int top = listStartY + (i*20);
			            int bottom = top + 20;
			
			            if(x>350 && x<450 && y>top && y<bottom){
			                strcpy(queryMonth,months[i]);
			                queryMonthMenu = 0;
			                break;
			            }
			        }
			    }
			
			    // ===== SCROLL UP =====
			    if(x>1050 && x<1100 && y>350 && y<380){
			        if(queryScrollIndex > 0)
			            queryScrollIndex--;
			    }
			
			    // ===== SCROLL DOWN =====
			    if(x>1050 && x<1100 && y>400 && y<430){
			        if(queryScrollIndex + 10 < queryResultCount)
			            queryScrollIndex++;
			    }
			
			    checkQueryPage();
			}
        }
        delay(10);
    }
}
