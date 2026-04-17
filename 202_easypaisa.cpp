#include <iostream>
#include <fstream>
#include<conio.h>
#include<iomanip>
#include<windows.h>
#include<string>
#include<chrono>
#include<sstream>
using namespace std;
//------GLOBAL VARIABLES------//
int tn=0;
fstream file;
int billcount=0;
int n=0;
int sizex=10;
int sizeofbill=10;
int currentuser=-1;
int sizeoftran=50;
string adminusername="maaz";
string adminpass="1234";
string manageruser="maaz";
string managerpass="1234";
//------STRUCT------//
struct user{
    string name;
    string account;
    string cnic;
    string pin;
    int balance;
    bool active;
};
struct bills{
    string id;
    string type;
    string company;
    int amount;
};
//----------------------UTILITY FUCNCTIONS--------------------//
string getTime() {
    auto now = chrono::system_clock::now();
    time_t t = chrono::system_clock::to_time_t(now);
    tm* tm = localtime(&t);
    ostringstream oss;
    oss << (tm->tm_mon + 1) << "/"      
        << tm->tm_mday << " "             
        << tm->tm_hour << ":"          
        << std::setw(2) << std::setfill('0') << tm->tm_min; 
    return oss.str();
}
void setcolor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}
void gotoxy(int x, int y) {
    COORD c;
    c.X = x;
    c.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}
void pausescreen(){
    setcolor(3);
    cout<<"PRESS ANY KEY TO CONTINUE. ";
    setcolor(7);
    getch();
    system("cls");
}
void header() {
    system("chcp 65001>nul");
    setcolor(2);
    cout << "███████ ███████ ███████ ██    ██ ██████   ███████ ██  ███████ ███████  \n";
    cout << "██      ██   ██ ██       ██  ██  ██   ██  ██   ██ ██  ██      ██   ██\n";
    cout << "█████   ███████ ███████   ████   ██████   ███████ ██  ███████ ███████\n";
    cout << "██      ██   ██      ██    ██    ██       ██   ██ ██       ██ ██   ██\n";
    cout << "███████ ██   ██ ███████    ██    ██       ██   ██ ██  ███████ ██   ██\n";
}
void loading(){
    setcolor(5);
    string load="loading";
    gotoxy(4,1);
    cout<<load;
    for(int i=0;i<10;i++){
        gotoxy(11+i,1);
        cout<<".";
        setcolor(7);
        Sleep(100);
    }
} 
string formatting(string name,int num){
    int count=0;
    string store;
    for(int i=0;i<name.length();i++){
        if(name[i]==' '){
            count++;
        }
        else if(count==num)
        {
           store=store+name[i];
        }
    }
    return store;
}

//---------------------------------------------//

//---------VALIDATING FUNCTIONS------//
bool idcheck(string id)
{   if(id.length()!=4){
    setcolor(4);
    cout<<"ID SHOULD BE OF 4 DIGITS.\n";
    return false;
}
    if(id[0]!='1'|| id[1]!='0'){
        setcolor(4);
        cout<<"BILL ID SHOULD BE IN THIS FORMAT 10XX.\n";
        return false;
    }
    
    return true;

}
bool cniccheck(string cnic){
    if(cnic.length()>13|| cnic.length()<13){
        setcolor(4);
        cout<<"CNIC SHOULD BE OF 13 DIGITS.\n";
        return false;
    }
    return true;

}
bool accountcheck(string account){
    if(account.length()>11 || account.length()<11){
        setcolor(4);
        cout<<"ACCOUNT NUMBER SHOULD BE OF 11 DIGITS.\n";
        setcolor(2);
        return false;
    }

     if(account[0]!='0' || account[1]!='3'){
        setcolor(4);
        cout<<"THE NUMBER SHOULD HAVE THIS PATTERN 03XXXXXXXXX\n";
        setcolor(2);
        return false;
    
        
    }
    return true;

}
bool pincheck(string pin){
    if(pin.length()<4||pin.length()>4){
        setcolor(4);
        cout<<"PIN MUST BE OF FOUR DIGITS.\n";
        setcolor(7);
        return false;
    }
    return true;
}
//--------------FILE FUNCTIONS---------------------//

//---------BILL FILES-------------------------------//
void savebill(bills *billing){
    file.open("bill.txt",ios::out);
    file<<billcount<<endl;
    for(int i=0;i<billcount;i++){
        file<<(billing+i)->id<<endl;
        file<<(billing+i)->type<<endl;
        file<<(billing+i)->company<<endl;
        file<<(billing+i)->amount<<endl;
        
    }
    file.close();
}
void loadbill(bills *&billing){
    file.open("bill.txt",ios::in);
    if(!file.is_open()){
        return;
    }
    file>>billcount;
    if(billcount>=sizeofbill){
        delete[]billing;
        sizeofbill=billcount+10;
        billing=new bills[sizeofbill];
    }
    for(int i=0;i<billcount;i++){
        file>>(billing+i)->id;
        file.ignore();
        getline(file,(billing+i)->type);
        getline(file,(billing+i)->company);
       
        file>>(billing+i)->amount;
        
    }
    file.close();
}
//------------------------------------------//


//--------------MAIN FILES-------------------//
void save(user *arr){
    file.open("easypaisa.txt",ios::out);
    file<<n<<endl;
    for(int i=0;i<n;i++){
        file<<(arr+i)->name<<endl;
        file<<(arr+i)->account<<endl;
        file<<(arr+i)->cnic<<endl;
        file<<(arr+i)->pin<<endl;
        file<<(arr+i)->balance<<endl;
        file<<(arr+i)->active<<endl;
    }
    file.close();
}
void takingfromfile(user *&arr){
    file.open("easypaisa.txt",ios::in);
    if(!file.is_open()){
        return;  }
    file>>n;
    file.ignore();
    if(n>=sizex){
      delete []arr;
      sizex=n+10;
      arr=new user[sizex];
    }
    for(int i=0;i<n;i++){
        getline(file,(arr+i)->name);
        file>>(arr+i)->account;
        file>>(arr+i)->cnic;
        file>>(arr+i)->pin;
        file>>(arr+i)->balance;
        file>>(arr+i)->active;
        file.ignore();
    }
    file.close();
}
//--------------------------------------//

//---------------TRANSACTION FILES-------------------//


void savingtraninfile(string tran[][6]){
    file.open("transaction.txt",ios::out);
    file<<tn<<endl;
    for(int k=0;k<tn;k++){
    for(int i=0;i<6;i++){
    file<<tran[k][i]<<endl;
    }
}
file.close();
    
}
void takingtranfile(string (*&tran)[6]){
    file.open("transaction.txt",ios::in);
    if(!file.is_open()){
        return;
    }
    file>>tn;
    file.ignore();
    if(tn>=sizeoftran){
        delete[]tran;
        sizeoftran=tn+100;
        tran=new string[sizeoftran][6];
    }
    
    string input;
    for(int i=0;i<tn;i++){
        getline(file, tran[i][0]);
        getline(file, tran[i][1]);
        getline(file, tran[i][2]);
        getline(file, tran[i][3]);
        getline(file, tran[i][4]);
        getline(file, tran[i][5]);
        
    }
    file.close();

}
//-----------------------------------------------//



//-------------------------MENU FUNCTIONS--------------------//

void mainmenu(){
    setcolor(3);
    cout<<"\n1)ADMIN LOGIN.\n";
    cout<<"2)MANAGER LOGIN.\n";
    cout<<"3)USER LOGIN.\n";
    cout<<"4)HOW TO USE(GUIDE).\n";
    cout<<"5)EXIT.\n";
    setcolor(7);

}
void adminmenu(){
    setcolor(3);
    cout<<"1)ADD USER.\n";
    cout<<"2)ADD BILL.\n";
    cout<<"3)VIEW BILLS.\n";
    cout<<"4)UPDATE BILL AMOUNT.\n";
    cout<<"5)UPDATE USER.\n";
    cout<<"6)DELETE USER.\n";
    cout<<"7)VIEW USERS.\n";
    cout<<"8)VIEW BLOCKED USERS.\n";
    cout<<"9)SEARCH USER.\n";
    cout<<"10)LOG OUT.\n";
    setcolor(7);

}
void managermenu(){
    setcolor(3);
    cout<<"1)VIEW USERS.\n";
    cout<<"2)TRANSACTION HISTORY.\n";
    cout<<"3)SEARCH TRANSACTION.\n";
    cout<<"4)TRANSACTION SUMMARY.\n";
    cout<<"5)ADJUST BALANCE.\n";
    cout<<"6)COMPARISON OF BILL VS ACCOUNT.\n";
    cout<<"7)LOG OUT.\n";
    setcolor(7);
}
void usermenu(){
    setcolor(3);
    cout<<"1)MONEY TRANSFER.\n";
    cout<<"2)BILL TRANSFER.\n";
    cout<<"3)CONTACT HELP.\n";
    cout<<"4)MY ACCOUNT.\n";
    cout<<"5)LOG OUT.\n";
    setcolor(7);
}
//------GUIDE FUNCTION-------
void mainguide(){
    system("cls");
    setcolor(13);
    cout<<"---------- HOW TO USE EASYPAISA SYSTEM --------------\n\n";

    setcolor(10);
    cout<<"STEP 1: ADMIN REGISTRATION\n";
    setcolor(7);
    cout<<"- New users CANNOT login directly.\n";
    cout<<"- Admin must ADD USER first.\n";
    cout<<"- Admin sets Account Number, PIN, Balance.\n\n";

    setcolor(10);
    cout<<"STEP 2: USER LOGIN\n";
    setcolor(7);
    cout<<"- User logs in using Phone/Account Number.\n";
    cout<<"- PIN must be correct.\n";
    cout<<"- Blocked users cannot login.\n\n";

    setcolor(10);
    cout<<"STEP 3: USER FEATURES\n";
    setcolor(7);
    cout<<"- Money Transfer\n";
    cout<<"- Bill Payment\n";
    cout<<"- Account Details\n";
    cout<<"- Transaction History\n\n";

    setcolor(10);
    cout<<"STEP 4: MANAGER ROLE\n";
    setcolor(7);
    cout<<"- View all users\n";
    cout<<"- View all transactions\n";
    cout<<"- Adjust user balance\n\n";

    setcolor(4);
    cout<<"NOTE:\n";
    cout<<"- If you are new, contact ADMIN first.\n";
    cout<<"- Wrong PIN or account will deny access.\n\n";

    pausescreen();
}

//--------ADMIN FUNCTIONS---------//
bool adminlogin( ){
    string inusername, inpass;
    setcolor(7);
    cout<<"ENTER THE USERNAME: ";
    cin>>inusername;
    cout<<"ENTER THE PASSWORD: ";
    cin>>inpass;
    setcolor(7);
    if(inusername==adminusername && inpass==adminpass){
        setcolor(13);
        cout<<"YOU HAVE SUCCESSFULLY LOGGED IN.\n";
        setcolor(2);
        return true;
    }
     setcolor(7);
        return false;
   
}
void adduser(user *&arr,string account,string pin,string cnic){
    if(n==sizex){
        sizex=sizex+10;
        user *temp;
        temp=new user[sizex];
        for(int i=0;i<n;i++){
            temp[i]=arr[i];
        }
        delete []arr;//deleting old memory.
        arr=temp;

    }
    setcolor(7);
    cin.ignore();
    cout<<"ENTER THE NAME OF THE USER: ";
    getline(cin,(arr+n)->name);
    cout<<"ENTER THE ACCOUNT NUMBER OR PHONE NUMBER: ";
    cin>>(arr+n)->account;
    account=(arr+n)->account;
    if(!accountcheck(account)){
        return;
    }
    
    for(int i=0;i<n;i++){
        if((arr+n)->account==(arr+i)->account){
            setcolor(4);
            cout<<"THE USER WITH SAME ACCOUNT NUMBER ALREADY EXISTED.\n";
            setcolor(7);
            return;
        }
    }
    cout<<"ENTER THE CNIC: ";
    cin>>(arr+n)->cnic;
    cnic=(arr+n)->cnic;
    if(!cniccheck(cnic)){
        return;
    }
    for(int i=0;i<n;i++){
        if((arr+n)->cnic==(arr+i)->cnic){
            setcolor(4);
            cout<<"CNIC CAN'T BE SAME.\nUSER WITH SAME CNIC ALREADY REGISTERED.\n";
            return;
        }
    }
    cout<<"ENTER THE PIN: ";
    cin>>(arr+n)->pin;
    pin=(arr+n)->pin;
    if(!pincheck(pin)){
        return;
    }
    cout<<"ENTER THE BALANCE: ";
    cin>>(arr+n)->balance;
    (arr+n)->active=true;
    setcolor(6);
    cout<<"THE USER ENTERED SUCCESSFULLY.\n";
    setcolor(7);
    n++;
    
    save(arr);

}
void addbill(bills *&billing){
    if(billcount==sizeofbill){
        sizeofbill=sizeofbill+10;
        bills*temp;
        temp=new bills[sizeofbill];
        for(int i=0;i<sizeofbill;i++){
            temp[i]=billing[i];
        }
        delete []billing;
        billing=temp;
    }
    setcolor(7);
    cout<<"ENTER THE ID OF THE BILL:";
    cin>>(billing+billcount)->id;
    string id=(billing+billcount)->id;
    if(!idcheck(id)){
        return ;
    }
    for(int i=0;i<billcount;i++){
        if(id==billing[i].id){
            setcolor(4);
            cout<<"BILL EXIST WITH SAME ID.\nCHANGE IT.\n";
            return;
        }

    }
    
    cin.ignore();
    cout<<"ENTER THE TYPE OF BILL: ";
    getline(cin,(billing+billcount)->type);
    
    cout<<"ENTER THE COMPANY:";
    getline(cin,(billing+billcount)->company);
    for(int i=0;i<billcount;i++){
        if((billing+billcount)->type==(billing+i)->type && (billing+billcount)->company==(billing+i)->company){
            setcolor(4);
            cout<<"BILL EXIST WITH SAME COMPANY AND TYPE.\nCHANGE IT.\n";
            return;
        }

    }
    
    cout<<"ENTER THE AMOUNT OF BILL:";
    cin>>(billing+billcount)->amount;
   
    setcolor(13);
    
    billcount++;
    cout<<"THE BILL HAS BEEN ADDED SUCCESSFULLY.\n";
    savebill(billing);

}
void viewbill(bills *billing){
    setcolor(13);
    int count=0;

    cout<<left<<setw(10)<<"SR"<<setw(20)<<"ID"<<setw(30)<<"TYPE"<<setw(30)<<"COMPANY"<<setw(25)<<"AMOUNT"<<endl;
    cout<<string(90,'-')<<endl;
    for(int i=0;i<billcount;i++){
    setcolor(10);
    cout<<left<<setw(10)<<i+1<<setw(20)<<(billing+i)->id<<setw(30)<<(billing+i)->type<<setw(30)<<(billing+i)->company<<setw(25)<<(billing+i)->amount<<endl;
    
    }
}
void updatebillamount(bills *billing,string id){
    setcolor(7);
    int found=-1;
    cout<<"ENTER THE ID:";
    cin>>id;
    if(!idcheck(id)){
        return;
    }
    for(int i=0;i<n;i++){
    if(id==(billing+i)->id){
        found=i;
        break;
    }
    }
    if(found!=-1){
    setcolor(4);
    cout<<"                   Current status of bill.\n";
    setcolor(13);
    cout<<left<<setw(25)<<"TYPE"<<setw(35)<<"COMPANY"<<setw(25)<<"AMOUNT"<<endl<<endl;
    setcolor(10);
    cout<<left<<setw(25)<<billing[found].type<<setw(35)<<billing[found].company<<setw(25)<<billing[found].amount<<endl;
    setcolor(7);
    
    int amount;
    cout<<"Enter the new amount of bill: ";
    cin>>amount;
    if(amount<0){
        setcolor(4);
        cout<<"Amount can never be negative.\n";
        return;
    }
    billing[found].amount=amount;
    setcolor(6);
    cout<<"The amount of bill is successfully updated.\n\n";
    setcolor(13);
    cout<<left<<setw(25)<<"TYPE"<<setw(35)<<"COMPANY"<<setw(25)<<"AMOUNT"<<endl<<endl;
    setcolor(10);
    cout<<left<<setw(25)<<billing[found].type<<setw(35)<<billing[found].company<<setw(25)<<billing[found].amount<<endl;
    setcolor(7);
    savebill(billing);



    }
    else{
        setcolor(4);
        cout<<"No bill exist with this id.\n";
        return;
    }
}
void deleteuser(user *arr, string account,string choice,string name){
    if(n==0){
        setcolor(2);
        cout<<"NO DATA TO DISPLAY.\n";
        setcolor(4);
        return;
    }
    int found=-1;
    bool foundname=false, foundaccount=false;
    cout<<"BY NAME OR ACCOUNT(N/A):";
    cin>>choice;
    if(choice=="a"|| choice=="A"){

    

    setcolor(7);
    cout<<"ENTER THE ACCOUNT NO OF THE USER :";
    cin>>account;

    if(!accountcheck(account)){
        return;
    }
   
    for(int i=0;i<n;i++){
    if(account==(arr+i)->account){
        found=i;
        foundaccount=true;
        break;
      }
     }
     if(!foundaccount){
        setcolor(4);
        cout<<"THIS ACCOUNT NUMBER DOESN'T EXIST.\n";
        return;

     }
    }
    else if(choice=="n"|| choice=="N"){
        cout<<"ENTER THE NAME OF THE USER: ";
        cin.ignore();
        getline(cin,name);
        for(int i=0;i<n;i++){
            if(name==(arr+i)->name){
                found=i;
                foundname=true;
                break;
            }
        }
        if(!foundname){
            setcolor(4);
            cout<<"NO USER EXIST WITH THIS NAME.\n";
            return;
        }
    }
    else{
        setcolor(4);
        cout<<">>OPTIONS ARE ONLY N AND A.\n";
        return;
    }
     if(found!=-1){
        for(int i=found;i<n-1;i++){
            arr[i]=arr[i+1];

       
        }
        n--;
        setcolor(6);
     cout<<"THE USER SUCCESSFULLY DELETED.\n";
        setcolor(7);
        save(arr);
     }
     
    
}
void viewuser(user *arr){
    setcolor(2);
    if(n==0){
    setcolor(4);
        cout<<"NO DATA TO DISPLAY.\n";
        setcolor(7);
        return;
    }
    setcolor(13);
    cout<<left<<setw(10)<<"SR"<<setw(25)<<"Name"<<setw(25)<<"ACCOUNT NUMBER"<<setw(15)<<"PIN"<<setw(15)<<"BALANCE"<<setw(0)<<"STATUS"<<endl;
    cout<<string(107,'-')<<endl;
    setcolor(7);
    
    setcolor(10);
    for(int i=0;i<n;i++){
    cout<<left<<setw(10)<<i+1<<setw(25)<<(arr+i)->name<<setw(25)<<(arr+i)->account<<setw(15)<<(arr+i)->pin<<setw(15)<<(arr+i)->balance<<setw(0)<<((arr+i)->active?"ACTIVE":"BLOCKED")<<endl;

    }
    setcolor(7);
}



//----single user display----//
void singleuser(user *arr,int found){
       setcolor(4);
        cout<<"       THE USER INFO.\n";
        setcolor(13);
        cout<<left<<setw(20)<<"NAME";
        setcolor(2);
        cout<<setw(20) <<(arr+found)->name<<endl;
        setcolor(13);
        cout<<left<<setw(20)<<"ACCOUNT";
        setcolor(2);
        cout<<setw(20) <<(arr+found)->account<<endl;
        setcolor(13);
        cout<<left<<setw(20)<<"PIN";
        setcolor(2);
        cout<<setw(20) <<(arr+found)->pin<<endl;
        setcolor(13);
        cout<<left<<setw(20)<<"BALANCE";
        setcolor(2);
        cout<<setw(20) <<(arr+found)->balance<<endl;
        setcolor(13);
        cout<<left<<setw(20)<<"STATUS";
        setcolor(2);
        cout<<setw(20) <<((arr+found)->active?"ACTIVE":"BLOCKED")<<endl;
        setcolor(7);

}
void searchuser(user *arr,string account, string choice,string name){
    if(n==0){
        setcolor(4);
        cout<<"NO USER REGISTERED AT THE MOMENT.\n";
        return;
        setcolor(7);
    }
    setcolor(7);
   
    cout<<"SEARCH BY NAME OR ACCOUNT(N/A):";
    cin>>choice;
    if(choice=="A"|| choice=="a"){
    setcolor(7);
    cout<<"ENTER THE ACCOUNT NUMBER OF THE USER WHOM YOU WANT TO SEARCH: ";
    cin>>account;
    if(!accountcheck(account)){
        return;
    }
    int foundaccount=-1;
    for(int i=0;i<n;i++){
    if(account==(arr+i)->account){
    foundaccount=i;
    break;
    }
    }
    
    if(foundaccount!=-1){
    singleuser(arr,foundaccount);
    }
    else{
        setcolor(4);
        cout<<"ACCOUNT DOESN'T EXIST.\n";
        setcolor(7);
        return;
    }
}
    else if(choice=="N"|| choice=="n"){
        setcolor(7);
        
        cout<<"ENTER THE NAME OF THE USER WHOM YOU WANT TO SEARCH: ";
        cin.ignore();
        getline(cin,name);
        int foundname=-1;
        for(int i=0;i<n;i++){
        if(name==(arr+i)->name){
            foundname=i;
            break;
        }
    }
    if(foundname!=-1){
    singleuser(arr,foundname);
    }
    else{
        setcolor(4);
        cout<<"USER WITH THIS NAME DOESN'T EXIST.\n";
        setcolor(7);
        return;
    }

        
    }
    else{
        setcolor(4);
        cout<<">>OPTION COULD BE A AND N ONLY.\n";
        return;

        setcolor(7);
    }



    }
    //---------update user menu-----
void updateusermenu(){
    setcolor(3);
    cout<<"1)CHANGE NAME.\n";
    cout<<"2)CHANGE ACCOUNT NUMBER.\n";
    cout<<"3)RESET PIN.\n";
    cout<<"4)UPDATE BALANCE.\n";
    cout<<"5)CHANGE STATUS.\n";
    cout<<"6)BACK.\n";
    setcolor(7);

}
//-----update user function-----//
void changename(user *arr,int found,string tran[][6]){
    int arrayfirsttran[tn];
    int firstcount=0,secondcount=0;
    int arraysecondtran[tn];
    int foundfirsttranname=-1;
    int foundsecondtranname=-1;
    string newname;
    string name;
    cout<<"ENTER THE OLD NAME:";
    cin.ignore();
    getline(cin,name);
    if(name!=(arr+found)->name){
        setcolor(4);
        cout<<"YOU HAVEN'T ENTERED OLD  NAME.\n";
        setcolor(7);
        return;
    }
    cout<<"ENTER THE NEW NAME:";
    getline(cin,newname);
    if(newname==(arr+found)->name){
        setcolor(4);
        cout<<"YOU HAVE ENTERED OLD  NAME.\nCHANGE IT.\n";
        setcolor(7);
        return;
     }
    (arr+found)->name=newname;
   
    for(int i=0;i<tn;i++){
        if(tran[i][0]==name){
            foundfirsttranname=i;
            arrayfirsttran[firstcount]=foundfirsttranname;
            firstcount++;
        }
        if(tran[i][2]==name){
            foundsecondtranname=i;
            arraysecondtran[secondcount]=foundsecondtranname;
            secondcount++;
        }
    }
    if(foundfirsttranname!=-1)
    {
    for(int i=0;i<firstcount;i++){
    tran[arrayfirsttran[i]][0]=newname;
    savingtraninfile(tran);
    }
    }
    if(foundsecondtranname!=-1)
    {
    for(int i=0;i<secondcount;i++){
    tran[arraysecondtran[i]][2]=newname;
    savingtraninfile(tran);
    }
    }

    save(arr);
    setcolor(5);
    cout<<"NAME CHANGED SUCCESSFULLY.\n";
    setcolor(7);
}
void changeaccountnumber(user *arr,string account,int found,string tran[][6] ){
    setcolor(7);
    int foundfirsttranaccount=-1,foundsecondtranaccount=-1;
    int arrayfirstaccounttran[tn];
    int arraysecondaccounttran[tn];
    int count1=0;
    int count2=0;
    string newaccount;
    cout<<"ENTER THE OLD ACCOUNT NUMBER:";
    cin>>account;
    if(!accountcheck(account)){
        return;
    }
    if(account!=(arr+found)->account){
        setcolor(4);
        cout<<"YOU HAVEN'T ENTERED THE OLD ACCOUNT NUMBER.\n";
        setcolor(7);
        return;
    }
    cout<<"ENTER THE NEW ACCOUNT NUMBER: ";
    cin>>newaccount;
    if(!accountcheck(newaccount)){
        return;
    }
    for(int i=0;i<n;i++){
        if(newaccount==(arr+i)->account){
            setcolor(4);
            cout<<"USER WITH SAME ACCOUNT NUMBER ALREADY EXISTED.\n";
            return;
        }
    }

    if(newaccount==(arr+found)->account){
        setcolor(4);
        cout<<"YOU HAVE ENTERED THE OLD ACCOUNT NUMBER.\nCHANGE IT.\n";
        setcolor(7);
        return;
    }
    (arr+found)->account=newaccount;
   
    for(int i=0;i<tn;i++){
        if(tran[i][1]==account){
            foundfirsttranaccount=i;
            arrayfirstaccounttran[count1]=foundfirsttranaccount;
            count1++;
        }
        if(tran[i][3]==account){
            foundsecondtranaccount=i;
            arraysecondaccounttran[count2]=foundsecondtranaccount;
            count2++;
        }
    }
    if(foundfirsttranaccount!=-1)
    {
    for(int i=0;i<count1;i++){
    tran[arrayfirstaccounttran[i]][1]=newaccount;
    savingtraninfile(tran);
    }
    }
    if(foundsecondtranaccount!=-1)
    {
    for(int i=0;i<count2;i++){
    tran[arraysecondaccounttran[i]][3]=newaccount;
    savingtraninfile(tran);
    }
    }
    save(arr);
    setcolor(5);
    cout<<"ACCOUNT CHANGED SUCCESSFULLY FROM BOTH FILES.\n";
    
}
void resetpinbyadmin(user arr[],string pin,int found){
    string confirmpin;
    string oldpin;
    cout<<"ENTER THE OLD PIN:";
    cin>>oldpin;
    if(!pincheck(oldpin)){
        return;
    }
    if(oldpin!=(arr+found)->pin){
        setcolor(4);
        cout<<"YOU HAVEN'T ENTER OLD PIN.\n";
        setcolor(7);
        return;
    }
    setcolor(7);
    cout<<"ENTER NEW PIN :";
    cin>>pin;
    if(!pincheck(pin)){
        return;
    }
    if(pin==(arr+found)->pin){
        setcolor(4);
        cout<<"YOU HAVE ENTERED OLD PIN.\nCHANGE IT.\n";
        setcolor(7);
        return;
    }
    cout<<"ENTER NEW PIN AGAIN TO CONFIRM :";
    cin>>confirmpin;
    if(!pincheck(confirmpin)){
        return;
    }
    if(confirmpin==pin){
    (arr+found)->pin=confirmpin;
    setcolor(5);
    cout<<"PIN, CHANGED SUCCESSFULLY.\n";
    setcolor(7);
    save(arr);

    }
    else{
        setcolor(4);
        cout<<"YOU HAVEN'T ENTERED THE SAME PIN.\n";
        setcolor(7);
        return;
    }
}
void updatebalance(user *arr,int found){
    int balance;
    setcolor(4);
    cout<<"   USER CURRENT BALANCE\n";
    setcolor(13);
    cout<<left<<setw(19)<<"BALANCE";
    setcolor(2);
    cout<<left<<setw(19)<<(arr+found)->balance<<endl;
    setcolor(7);
    string choice;
    cout<<"DO YOU WANT TO ADJUST MONEY(Y/N):";
    cin>>choice;
    if(choice=="y"|| choice=="Y"){
    cout<<"ENTER THE AMOUNT YOU WANT TO ADJUST(+,-):";
    cin>>balance;
    if(balance+(arr+found)->balance<0){
        setcolor(4);
        cout<<"BALANCE CAN NEVER BE NEGATIVE.\n";
        return;
    }
    (arr+found)->balance=(arr+found)->balance+balance; 
    setcolor(13);
    cout<<"BALANCE, CHANGED SUCCESSFULLY.\n";
    setcolor(7);
    save(arr);
    }
    else if(choice=="n" || choice=="N"){
        return;
    }
    else{
        setcolor(4);
        cout<<">>OPTIONS ARE ONLY (Y/N).\n";
        setcolor(7);
        return;
    }
}
void changestatus(user arr[],int found){
    setcolor(4);
    cout<<"     USER CURRENT STATUS.\n";
    setcolor(13);
    cout<<left<<setw(20)<<"STATUS";
    setcolor(2);
    cout<<left<<setw(20)<<((arr+found)->active?"UNBLOCKED":"BLOCKED")<<endl;
    string choice;
    setcolor(7);
    cout<<"ENTER 'B' FOR BLOCK AND 'UB' FOR UNBLOCK: ";
    cin>>choice;
    if(choice=="B"|| choice=="b"){
        if((arr+found)->active==false){
        setcolor(4);
        cout<<"THE USER IS ALREADY BLOCKED.\n";
        setcolor(7);
        return;
        }
        (arr+found)->active=false;
        save(arr);
        setcolor(13);
        cout<<"USER IS BLOCKED SUCCESSFULLY.\n";
    }
    else if(choice=="ub"|| choice=="UB"){
        if((arr+found)->active==true){
        setcolor(4);
        cout<<"THE USER IS ALREADY UNBLOCKED.\n";
        return;
        }
        (arr+found)->active=true;
        save(arr);
        setcolor(13);
        cout<<"THE USER IS UNBLOCKED SUCCESSFULLY.\n";
    }
    else{
        setcolor(4);
        cout<<">>OPTIONS ARE ONLY B AND UB.\n";
        return;
    }
}
//-------------------------------//
void updateuser(user arr[],string account,string pin,string tran[][6],string choice,string name){
    int found=-1;
    bool updateuserinfo=true;
    int choiceS;
    bool foundaccount=false;
    bool foundname=false;
    
    if(n==0)
    {
    setcolor(4);
    cout<<"NO USER REGISTERED AT THE MOMENT.\n";
    setcolor(7);
    return;
    }
    cout<<"SEARCH THE USER BY NAME OR ACCOUNT(N/A):";
    cin>>choice;
    if(choice=="a"|| choice=="A"){
    setcolor(7);
    cout<<"ENTER THE ACCOUNT NUMBER: ";
    cin>>account;
    if(!accountcheck(account)){
        return ;
    }
   
    for(int i=0;i<n;i++){
        if(account==(arr+i)->account){
            found=i;
            foundaccount=true;
            break;
        }
    }
    if(!foundaccount){
        setcolor(4);
        cout<<"ACCOUNT DOESN'T EXIST.\n";
        return;
    }
  }
    else if(choice=="N"|| choice=="n"){
    cout<<"ENTER THE NAME:";
    cin.ignore();
    getline(cin,name);
    for(int i=0;i<n;i++){
        if(name==(arr+i)->name){
            found=i;
            foundname=true;
            break;
        }
    }
    if(!foundname){
        setcolor(4);
        cout<<"NO USER EXIST WITH THIS NAME.\n";
        return;
    }

    }
    else{
        setcolor(4);
        cout<<">>OPTIONS ARE ONLY N AND A.\n";
        return;
    }

    if(found!=-1){
    if(foundaccount){
    setcolor(13);
    cout<<"YOU HAVE ENTERED CORRECT ACCOUNT NUMBER.\n";
    pausescreen();
    }
    if(foundname){
    setcolor(13);
    cout<<"YOU HAVE ENTERED CORRECT NAME.\n";
    pausescreen();
    }
    while (updateuserinfo){
    updateusermenu();
    setcolor(7);
    cout<<"ENTER THE ABOVE OPTIONS: ";
    cin>>choiceS;
    switch(choiceS){
        case 1:
        changename(arr,found,tran);
        pausescreen();
        break;
        case 2:
        changeaccountnumber(arr,account,found,tran);
        pausescreen();
        break;
        case 3:
        resetpinbyadmin(arr,pin,found);
        pausescreen();
        break;
        case 4:
        updatebalance(arr,found);
        pausescreen();
        break;
        case 5:
        changestatus(arr,found);
        pausescreen();
        break;
        case 6:
        updateuserinfo=false;
        break;
        default:
        setcolor(4);
        cout<<">>ENTER THE VALID OPTIONS.\n";
        setcolor(7);
    }
    }
}
}
void viewblockuser(user *arr){
    if(n==0){
        setcolor(4);
        cout<<"NO user is registered.\n";
        return;
    }
    int count=0;
    int found=-1;
    int  array[n];
    for(int i=0;i<n;i++){
        if((arr+i)->active==false){
            found=i;
            array[count]=found;
            count++;          
        }
    }
    if(found!=-1){
    setcolor(13);
    cout<<left<<setw(10)<<"SR"<<setw(25)<<"Name"<<setw(25)<<"ACCOUNT NUMBER"<<setw(15)<<"PIN"<<setw(18)<<"BALANCE"<<setw(12)<<"STATUS"<<endl;
    cout<<string(110,'-')<<endl;
    setcolor(7);
    setcolor(2);
    for(int i=0;i<count;i++){
    cout<<left<<setw(10)<<i+1<<setw(25)<<(arr+array[i])->name<<setw(25)<<(arr+array[i])->account<<setw(15)<<(arr+array[i])->pin<<setw(18)<<(arr+array[i])->balance<<setw(12)<<((arr+array[i])->active?"UNBLOCKED":"BLOCKED")<<endl;
    }
    setcolor(7);
 }
 else{
    setcolor(4);
    cout<<"NO USER IS BLOCKED.\n";
    setcolor(7);
    return;
 }
}
//----------------------------MANAGER FUNCTIONS----------------------//
bool managerlogin(){
    string manuser,manpass;
    setcolor(7);
    cout<<"ENTER THE USERNAME:";
    cin>>manuser;
    cout<<"ENTER THE PASSWORD: ";
    cin>>manpass;
    if(manageruser==manuser && managerpass==manpass){
        setcolor(6);
        cout<<"YOU HAVE SUCCESSFULLY LOGGED IN.\n";
        setcolor(7);
        return true;
    }
    else{
        return false;
    }
}

void adjustbalance(user *arr,string account,string choice,string name){
    if(n==0){
        setcolor(4);
        cout<<"NO USER REGISTERED.\n";
        setcolor(7);
        return;
    }
    int found=-1;
    
    bool foundaccount=false;
    bool foundname=false;
    cout<<"BY ACCOUNT OR NAME(A/N):";
    cin>>choice;
    if(choice=="A" || choice== "a"){
    setcolor(7);
    cout<<"ENTER THE ACCOUNT NUMBER:";
    cin>>account;
    if(!accountcheck(account)){
        return;
    }
   
    for(int i=0;i<n;i++){
        if(account==arr[i].account){
            found=i;
            foundaccount=true;
            break;
        }
    }
    if(!foundaccount){
        setcolor(4);
        cout<<"ACCOUNT NUMBER DOESN'T EXIST.\n";
        setcolor(7);
        return;

    }
    }
    else if(choice=="n"|| choice=="N")
    {cout<<"ENTER THE NAME OF THE USER: ";
     cin.ignore();
     getline(cin,name);
     for(int i=0;i<n;i++){
        if(name==(arr+i)->name){
            found=i;
            foundname=true;
            break;
        }
     }
     if(!foundname){
        setcolor(4);
        cout<<"NO USER EXIST WITH THIS NAME.\n";
        return;
     }

    }
    
    if(found!=-1){
        setcolor(13);
        cout<<left<<setw(25)<<"ACCOUNT HOLDER NAME:";
        setcolor(10);
        cout<<setw(20)<<arr[found].name<<endl;
        setcolor(13);
        cout<<left<<setw(25)<<"CURRENT BALANCE:";
        setcolor(10);
        cout<<setw(20)<<(arr+found)->balance<<endl;
        int amount;
        setcolor(7);
        cout<<"ENTER THE AMOUNT YOU WANT TO ADJUST(+/-):";
        cin>>amount;
        if(amount+arr[found].balance<0){
            setcolor(4);
            cout<<"BALANCE CAN NEVER BE NEGATIVE.\n";
            setcolor(2);
            return;
        }
        arr[found].balance=arr[found].balance+amount;
        setcolor(6);
        cout<<"THE AMOUNT IS ADJUSTED SUCCESSFULLY.\n";
        setcolor(7);
        save(arr);      
    }
    
        
    
}
void viewalltran(string tran[][6]){
    int count=0;
    if(tn==0){
    setcolor(4);
    cout<<"NO DATA TO DISPLAY.\n";
    setcolor(7);
    return;
    }
    setcolor(13);
    cout<<left<<setw(10)<<"SR"<<setw(20)<< " SENDER NAME"<<setw(25)<<"SENDER ACCOUNT"<<setw(25)<<"RECEIVER NAME"<<setw(25)<<"RECEIVER ACCOUNT"<<setw(15)<<"AMOUNT"<<setw(15)<<"TIME"<<endl;
    cout<<string(130,'-')<<endl;
    setcolor(10);

    for(int i=0;i<tn;i++){
        
    cout<<left<<setw(10)<<i+1<<setw(20)<<tran[i][0]<<setw(25)<<tran[i][1]<<setw(25)<<tran[i][2]<<setw(25)<<tran[i][3]<<setw(15)<<tran[i][4]<<setw(15)<<tran[i][5]<<endl;

    }
}
void searchtransaction(user *arr,string account,string tran[][6],string choice,string name){
    if(tn==0){
    setcolor(4);
    cout<<"NO TRANSACTION HAS OCCURED TILL.";
    return;
    }
    setcolor(7);
    int countname=0;
    int count=0;
    int foundaccount=-1;
    int foundname=-1;
    bool foundtransactionname=false;
    bool foundtransactionaccount=false;

    cout<<"SEARCH BY NAME OR ACCOUNT(N/A):";
    cin>>choice;
    if(choice=="N"|| choice=="n"){
    cout<<"ENTER THE NAME OF THE USER: ";
    cin.ignore();
    getline(cin,name);
    for(int i=0;i<n;i++){
    if(name==(arr+i)->name){
    foundname=i;
    break;
        }
    }
        if(foundname!=-1){
        
        for(int i=0;i<tn;i++){
        if(tran[i][0]==(arr+foundname)->name|| tran[i][2]==(arr+foundname)->name){
        foundtransactionname=true; 
        break;
            }
        }
        if(foundtransactionname){
        setcolor(13);
        cout<<left<<setw(10)<<"SR"<<setw(20)<<"SENDER NAME"<<setw(25)<<"SENDER ACCOUNT"<<setw(25)<<"RECEIVER NAME"<<setw(25)<<"RECEIVER ACCOUNT"<<setw(15)<<"AMOUNT"<<setw(15)<<"TIME"<<endl;
        cout<<string(135,'-')<<endl;
        for(int i=0;i<tn;i++){
        if(tran[i][0]==(arr+foundname)->name|| tran[i][2]==(arr+foundname)->name){
                setcolor(10);
                cout<<left<<setw(10)<<countname+1<<setw(20)<<tran[i][0]<<setw(25)<<tran[i][1]<<setw(25)<<tran[i][2]<<setw(25)<<tran[i][3]<<setw(15)<<tran[i][4]<<setw(15)<<tran[i][5]<<endl; 
                countname++; 
            }
        }
        }
        if(!foundtransactionname){
            setcolor(4);
            cout<<"THE USER HAS NO TRANSACTION HISTORY.\n";
            return;
        }
    }
    else{
        setcolor(4);
        cout<<"THE USER WITH THIS NAME DOESN'T EXIST.\n";
        return;
    }
    }
    else if(choice=="A"|| choice=="a"){
        setcolor(7);
        cout<<"ENTER THE ACCOUNT OF THE USER:";
        cin>>account;
        if(!accountcheck(account)){
            return;
        }
        for(int i=0;i<n;i++){
            if(account==(arr+i)->account){
                foundaccount=i;
                break;
            }
        }
        if(foundaccount!=-1){
        for(int i=0;i<tn;i++){
            if(tran[i][1]==(arr+foundaccount)->account|| tran[i][3]==(arr+foundaccount)->account){
            foundtransactionaccount=true;
            break;
            }
        }
        if(foundtransactionaccount){
        setcolor(13);
        cout<<left<<setw(10)<<"SR"<<setw(20)<<"SENDER NAME"<<setw(25)<<"SENDER ACCOUNT"<<setw(25)<<"RECEIVER NAME"<<setw(25)<<"RECEIVER ACCOUNT"<<setw(15)<<"AMOUNT"<<setw(15)<<"TIME"<<endl;
        cout<<string(135,'-')<<endl;
        for(int i=0;i<tn;i++){
            if(tran[i][1]==(arr+foundaccount)->account|| tran[i][3]==(arr+foundaccount)->account){
            setcolor(10);
            cout<<left<<setw(10)<<count+1<<setw(20)<<tran[i][0]<<setw(25)<<tran[i][1]<<setw(25)<<tran[i][2]<<setw(25)<<tran[i][3]<<setw(15)<<tran[i][4]<<setw(15)<<tran[i][5]<<endl; 
            count++;  
            }
            
        }

        }
        if(!foundtransactionaccount){
                setcolor(4);
                cout<<"THE USER HAS NO TRANSACTION HISTORY.\n";
                return;
            }
        }
        else{
            setcolor(4);
            cout<<"THE USER WITH THIS ACCOUNT DOESN'T EXITST.\n";
            return;
        }
    }
    else {
        setcolor(4);
        cout<<">>OPTIONS ARE ONLY N AND A.\n";
        return;
    }
}
void transactionsummary(user *arr,string tran[][6]){
    if(tn==0){
        setcolor(4);
        cout<<"NO TRANSACTION HISTORY.\n";
        return;
    }
    string datepart, date;
    int sum=0;
    int count=0;
    int array[tn];
    
    setcolor(8);
    cout<<"ENTER THE MONTH AND DATE(M/DD):";
    cin>>date;
    
    

    bool foundtransaction=false;
    for(int i=0;i<tn;i++){
    datepart=formatting(tran[i][5],0);
    if(datepart==date){
        array[count]=i;
        count++;
        foundtransaction=true;
    }
    }
    if(foundtransaction){
    setcolor(13);
    cout<<"\n                           TRANSACTION HISTORY OF "<<date<<endl<<endl;
    cout<<left<<setw(10)<<"SR"<<setw(20)<<"SENDER NAME"<<setw(25)<<"SENDER ACCOUNT"<<setw(25)<<"RECEIVER NAME"<<setw(25)<<"RECEIVER ACCOUNT"<<setw(15)<<"AMOUNT"<<setw(15)<<"TIME"<<endl;
    cout<<string(135,'-')<<endl;
    setcolor(10);
    for(int i=0;i<count;i++){
        cout<<left<<setw(10)<<i+1<<setw(20)<<tran[array[i]][0]<<setw(25)<<tran[array[i]][1]<<setw(25)<<tran[array[i]][2]<<setw(25)<<tran[array[i]][3]<<setw(15)<<tran[array[i]][4]<<setw(15)<<tran[array[i]][5]<<endl;
        sum=sum+stoi(tran[array[i]][4]);
    }
}
if(!foundtransaction){
    setcolor(4);
    cout<<"NO TRANSACTION HISTORY FOUND FOR "<<date<<endl;
    return;
}
setcolor(13);
cout<<"\nTOTAL AMOUNT TRANSFERRED ON "<<date<<" IS ";
setcolor(6);
cout<<sum<<endl<<endl;

}

void billvsmoney(string (*tran)[6]){
    bool foundtransaction=false;
    string date, datepart;
    int count=0;
    int array[tn];
     setcolor(8);
    cout<<"ENTER THE MONTH AND DATE(M/DD):";
    cin>>date;
    if(date[1]!='/'&& date[2]!='/'){
        setcolor(4);
        cout<<">>FORMAT SHOULD BE(M/DD)->(1/25).\n";
        return;
    }
    if(date.length()!=4){
        setcolor(4);
        cout<<">>FORMAT SHOULD BE(M/DD)->(1/25).\n";
        return;
    }
    
    for(int i=0;i<tn;i++){
    datepart=formatting(tran[i][5],0);
    if(datepart==date){
        array[count]=i;
        count++;
        foundtransaction=true;
    }
    }
    if(!foundtransaction){
    setcolor(4);
    cout<<"NO TRANSACTION HISTORY FOUND FOR "<<date<<endl;
    return;
    }

    int countofaccount=0;
    int sumaccount=0;
    int sumbill=0;
    int countofbill=0;
    bool account=false;
    bool bill=false;
    int arrayaccount[tn];
    int arraybill[tn];
    setcolor(7);
    if(foundtransaction){
    for(int i=0;i<count;i++){
    if(tran[array[i]][3].length()==11){
        arrayaccount[countofaccount]=array[i];
        countofaccount++;
        account=true;
        }
     else if(tran[i][3].length()==4){
        arraybill[countofbill]=array[i];
        countofbill++;
        bill=true;
            }
        }

    
    }
    
    if(account){
        setcolor(13);
        cout<<"\n                  ACCOUNT HISTORY OF "<<date<<endl<<endl;
        cout<<left<<setw(10)<<"SR"<<setw(25)<<"SENDER NAME"<<setw(30)<<"SENDER ACCOUNT"<<setw(30)<<"RECEIVER NAME"<<setw(25)<<"RECEIVER ACCOUNT"<<setw(15)<<"AMOUNT"<<setw(15)<<"TIME"<<endl;
        cout<<string(145,'-')<<endl;
        for(int i=0;i<countofaccount;i++){
            setcolor(10);
        cout<<left<<setw(10)<<i+1<<setw(25)<<tran[arrayaccount[i]][0]<<setw(30)<<tran[arrayaccount[i]][1]<<setw(30)<<tran[arrayaccount[i]][2]<<setw(25)<<tran[arrayaccount[i]][3]<<setw(15)<<tran[arrayaccount[i]][4]<<setw(15)<<tran[arrayaccount[i]][5]<<endl;
        sumaccount=sumaccount+stoi(tran[arrayaccount[i]][4]);
        }
        setcolor(6);
        cout<<"\nTHE MONEY TRANSFERRED THROUGH ACCOUNT ON "<<date<<" IS "<<sumaccount<<endl<<endl;

    }
    if(bill){
          setcolor(13);
        cout<<"\n                  BILLS HISTORY OF "<<date<<endl<<endl;
        cout<<left<<setw(10)<<"SR"<<setw(25)<<"SENDER NAME"<<setw(30)<<"SENDER ACCOUNT"<<setw(30)<<"RECEIVER NAME"<<setw(25)<<"RECEIVER ACCOUNT"<<setw(15)<<"AMOUNT"<<setw(15)<<"TIME"<<endl;
        cout<<string(145,'-')<<endl;
        for(int i=0;i<countofbill;i++){
        setcolor(10);
        cout<<left<<setw(10)<<i+1<<setw(25)<<tran[arraybill[i]][0]<<setw(30)<<tran[arraybill[i]][1]<<setw(30)<<tran[arraybill[i]][2]<<setw(25)<<tran[arraybill[i]][3]<<setw(15)<<tran[arraybill[i]][4]<<setw(15)<<tran[arraybill[i]][5]<<endl;
        sumbill=sumbill+stoi(tran[arraybill[i]][4]);
        }
        setcolor(6);
        cout<<"\nTHE MONEY TRANSFERRED THROUGH BILLS ON "<<date<<" IS "<<sumbill<<endl<<endl;

    }
    if(!bill){
        setcolor(4);
        cout<<"NO TRANSACTION HAPPENED THROUGH BILLS ON "<<date<<endl;
        return;
    }
    if(!account){
        setcolor(4);
        cout<<"NO TRANSACTION HAPPENED THROUGH ACCOUNTS ON "<<date<<endl;
        return;

    }





}


//-----------USER FUNCTIONS--------------//
bool userlogin(user *arr,string pin, string account){
    int loginattempts=0;
    setcolor(7);
    int found;

    cout<<"ENTER YOUR ACCOUNT NUMBER:";
    cin>>account;
    if(!accountcheck(account)){
        return false;
    }
    bool foundpinpassword=false;
    for(int i=0;i<n;i++){
    if( account==(arr+i)->account){
        currentuser=i;
        if(arr[currentuser].active==false){
        setcolor(4);
        cout<<"YOUR ACCOUNT IS BLOCKED.\n";
        setcolor(7);
        return false;
        }
        do
        {setcolor(7);
        cout<<"ENTER YOUR PIN: ";
        cin>>pin;
        if(loginattempts!=2){
        if(!pincheck(pin)) {
        }
        }
        if(arr[currentuser].pin!=pin){
        if(loginattempts!=2){
        setcolor(4);
        cout<<"YOU ARE ENTERING WRONG PIN.\n";
        }
        loginattempts++;
        }
        if(loginattempts==2){
            setcolor(4);
            cout<<"ANOTHER  WRONG ATTEMPT , YOUR ACCOUNT WILL BE BLOCKED.\n";
        }
        if(loginattempts==3)
        {
        setcolor(4);
        cout<<"YOU HAVE MADE 3 WRONG ATTEMPTS.\n";
        cout<<"YOUR ACCOUNT IS BLOCKED.\n";
        arr[currentuser].active=false;
        save(arr);
        return false; 
        } 
          }while(arr[currentuser].pin!=pin );
            
        setcolor(6);
        cout<<"YOU HAVE SUCCESSFULLY LOGGED IN.\n";
        cout<<"WELCOME , ";
        setcolor(5);
        cout<<(arr+i)->name<<endl;
        setcolor(6);
        foundpinpassword=true;
        return true;
     }
  }
  if(!foundpinpassword){
    setcolor(4);
    cout<<"YOU HAVE ENTERED INCORRECT ACCOUNT NUMBER.\nYOU MUST BE ADDED BY ADMIN.\n";
    setcolor(7);
    return false;
  }
  return false;
 }
void moneyTRANSFER(user *arr,string account,string tran[][6], string choice,string name){
    setcolor(7);
    bool foundname=false;
    bool foundaccount=false;
    int found=-1;
   
    cout<<"ENTER THE RECEIVER NAME OR ACCOUNT(N/A):";
    cin>>choice;
    if(choice=="N"|| choice=="n"){
        cout<<"ENTER THE NAME: ";
        cin.ignore();
        getline(cin,name);
        if(name==arr[currentuser].name){
            setcolor(4);
            cout<<"YOU CAN'T SEND MONEY TO YOURSELF.\n";
            return;
        }
        
    
    for(int i=0;i<n;i++){
    if(name==(arr+i)->name){
    foundname=true;
    found=i;
    if(arr[found].active==false){
    setcolor(4);
    cout<<"USER IS BLOCKED. YOU CAN'T SEND MONEY.\n";
    setcolor(7);
    return; }
    break;
    }
  }
    if(!foundname)
    {
    setcolor(4);
    cout<<"NO USER EXIST WITH THIS NAME.\n";
    return;
    }
}
    else if(choice=="a"|| choice=="A"){
    cout<<"ENTER THE RECEIVER ACCOUNT NUMBER: ";
    cin>>account;
    if(!accountcheck(account))
        return ;
    if(account==arr[currentuser].account)
    {
        setcolor(4);
        cout<<"YOU CAN'T SEND MONEY TO YOURSELF.\n";
        setcolor(7);
        return;
    }
    
    for(int i=0;i<n;i++){
    if(account==(arr+i)->account){
        foundaccount=true;
        found=i;
        if(arr[found].active==false){
        setcolor(4);
        cout<<"THE USER IS BLOCKED.YOU CAN'T SEND MONEY.\n";
        setcolor(7);
        return;
         }
        break;
       }
    }
    if(!foundaccount){
    setcolor(4);
    cout<<"THIS ACCOUNT NUMBER DOESN'T  EXIST.\n";
    setcolor(7);
    return;
}
}
else
{
    setcolor(4);
    cout<<">>OPTIONS ARE ONLY N AND A.\n";
    return;

}


    if(found!=-1){
    setcolor(13);
    cout<<"RECEIVER ACCOUNT INFO: \n";
    cout<<left<<setw(25)<<"Name";
    setcolor(10);
    cout<<setw(18)<<arr[found].name<<endl;
    setcolor(13);
    cout<<left<<setw(25)<<"ACCOUNT NUMBER";
    setcolor(10);
    cout<<setw(18)<<arr[found].account<<endl;
    int amount;
    setcolor(7);
    cout<<"ENTER THE AMOUNT YOU WANT TO TRANSFER: ";
    cin>>amount;
    if(amount<0){
        setcolor(4);
        cout<<"YOU CAN'T ADD NEGATIVE AMOUNT.\n";
        setcolor(7);
        return;
    }
    if(amount>arr[currentuser].balance){
        setcolor(4);
        cout<<"INSUFFICIENT BALANCE.\n";
        setcolor(7);
        return; }
    arr[found].balance=arr[found].balance+amount;
    arr[currentuser].balance=arr[currentuser].balance-amount;

    setcolor(6);
    cout<<"YOUR TRANSACTION IS SUCCESSFULL.\n";
    setcolor(7);
   
       tran[tn][0]=arr[currentuser].name;
       tran[tn][1]=arr[currentuser].account;
       tran[tn][2]=arr[found].name;
       tran[tn][3]=arr[found].account;
       tran[tn][4]=to_string(amount);
       tran[tn][5]=getTime();
        tn++;  
       savingtraninfile(tran);

    setcolor(7);
    save(arr);
    }

}
void billTRANSFER(bills *billing,user *arr,string tran[][6]){
    string id;
    setcolor(7);
    cout<<"ENTER THE BILL ID:";
    cin>>id;
    if(!idcheck(id)){
        return;
    }
    int found=-1;
    for(int i=0;i<billcount;i++){
    if(id==billing[i].id){
        found=i;
        break;
    }
}
if(found!=-1){
    setcolor(13);
    cout<<left<<setw(25)<<"TYPE"<<setw(35)<<"COMPANY"<<setw(25)<<"AMOUNT"<<endl<<endl;
    setcolor(10);
    cout<<left<<setw(25)<<billing[found].type<<setw(35)<<billing[found].company<<setw(25)<<billing[found].amount<<endl;
    setcolor(7);

}
else{
    setcolor(4);
    cout<<"NO BILL EXIST WITH THIS ID.\n";
    return;
}
string option;
setcolor(7);
cout<<"DO YOU WANT TO PAY THE BILL(YES/NO):";
cin>>option;
if(option=="YES"|| option=="yes"){
    if(arr[currentuser].balance<billing[found].amount){
        setcolor(4);
        cout<<"YOUR BALANCE IS LESS THAN  BILL AMOUNT.\n";
        return;
        setcolor(7);

    }
    arr[currentuser].balance=arr[currentuser].balance-billing[found].amount;
    setcolor(6);
    cout<<"YOU HAVE SUCCESSFULLY PAID THE BILL.\n";
    setcolor(7);

    tran[tn][0]=arr[currentuser].name;
    tran[tn][1]=arr[currentuser].account;
    tran[tn][2]=billing[found].company;
    tran[tn][3]=billing[found].id;
    tran[tn][4]=to_string(billing[found].amount);
    tran[tn][5]=getTime();
    tn++;  
    savingtraninfile(tran);
    save(arr);
}
else if(option=="NO"|| option =="no"){
    return;
}
}
//------USER CONTACT MENU
void contacctmenu(){
    setcolor(3);
    cout<<"1)HELPLINE NUMBER.\n";
    cout<<"2)EMAIL SUPPORT.\n";
    cout<<"3)BACK.\n";
    setcolor(7);
}
//-----CONTACT HELP FUNCTIONS-----//

void helplineno(){
    setcolor(4);
    cout<<"CONTACT TO THIS NUMBER FOR ANY QUERIE.\n";
    cout<<"111-003-737"<<endl;
    setcolor(7);
}
void emailsupport(){
    setcolor(4);
    cout<<"REPORT TO THIS EMAIL FOR ANY QUERIE.\n";
    cout<<"support@easypaisa.com.\n";
    setcolor(7);
}
//----HELP &FAQS MENU-----//
void helpfaqsmenu(){
    setcolor(3);
    cout<<"1)HOW TO SEND OR RECEIVE MONEY.\n";
    cout<<"2)HOW TO PAY BILLS AND MOBILE CHARGE.\n";
    cout<<"3)HOW TO RESET PIN OR PASSWORD.\n";
    cout<<"4)BACK.\n";
}    
//------USER ACCOUNT MENU------//
void myaccountmenu(){
    setcolor(3);
    cout<<"1)ACCOUNT DETAILS.\n";
    cout<<"2)PIN CHANGE.\n";
    cout<<"3)TRANSACTION HISTORY.\n";
    cout<<"4)BACK \n";
    setcolor(7);
    
}
//--------USER ACCOUNT -------//
void accountdetails(user *arr){
    setcolor(13);
    cout<<left<<setw(20)<<"Name";
    setcolor(2);
    cout<<setw(35)<<arr[currentuser].name<<endl;
    setcolor(13);
    cout<<left<<setw(20)<<"ACCOUNT NUMBER";
    setcolor(2);
    cout<<setw(35)<<arr[currentuser].account<<endl;
    setcolor(13);
    cout<<left<<setw(20)<<"CNIC";
    setcolor(2);
    cout<<setw(35)<<(arr+currentuser)->cnic<<endl;
    setcolor(13);
    cout<<left<<setw(20)<<"BALANCE"<<setw(35);
    setcolor(2);
    cout<<arr[currentuser].balance<<endl;
    setcolor(13);
    cout<<left<<setw(20)<<"STATUS";
    setcolor(2);
    cout<<setw(35)<<((arr+currentuser)->active?"ACTIVE":"INACTIVE")<<endl;
    setcolor(7);
}
void pinchange(user *arr,string pin,string cnic){

    setcolor(7);
    cout<<"ENTER YOUR CNIC:";
    cin>>cnic;
    if(!cniccheck(cnic))
        return;
    if((arr+currentuser)->cnic==cnic)
    {
    cout<<"ENTER YOUR OLD PIN: ";
    cin>>pin;
    if(!pincheck(pin))
    {
    return;
    }
    if(pin==arr[currentuser].pin)
    {
        string newpin;
        string confirmpin;
        cout<<"ENTER THE NEW PIN: ";
        cin>>newpin;
        if(!pincheck(newpin))
            return;
        
        if(newpin==(arr+currentuser)->pin){
            setcolor(4);
            cout<<"YOU HAVE ENTERED YOUR OLD PIN.\nCHANGE IT.\n";
            return;
        }
        cout<<"CONFIRM YOUR NEW PIN: ";
        cin>>confirmpin;
        if(!pincheck(confirmpin))
            return;
        if(newpin==confirmpin){
        arr[currentuser].pin=confirmpin;
        save(arr);
        setcolor(6);
        cout<<"YOU HAVE SUCCESSFULLY CHANGED YOUR PIN ";
        setcolor(3);
        cout<<arr[currentuser].name<<endl;
        setcolor(7);
        }
        else{
            setcolor(4);
            cout<<"YOU HAVEN'T ENTERED THE SAME PIN.\n";
            setcolor(7);
            return;
        }
    }
    else{
        setcolor(4);
        cout<<"YOU HAVEN'T ENTERED YOUR OLD PIN.\n";
        setcolor(7);
    }
    setcolor(7);
    
  }
    else{
        setcolor(4);
        cout<<"YOU HAVE ENTERED WRONG CNIC.\n";
        return;
    }
 
}
void usertranview(string tran[][6],user arr[]){
    bool foundtransaction=false;
    int count=0;
    for(int i=0;i<tn;i++){
    if(tran[i][1]==arr[currentuser].account||tran[i][3]==arr[currentuser].account ){
    foundtransaction=true;
    }
 }
    if(foundtransaction){
    setcolor(13);
    cout<<left<<setw(10)<<"SR"<<setw(30)<< " SENDER NAME"<<setw(25)<<"SENDER ACCOUNT"<<setw(25)<<"RECEIVER NAME"<<setw(25)<<"RECEIVER ACCOUNT"<<setw(17)<<"AMOUNT"<<setw(8)<<"TIME"<<endl;
    cout<<string(144,'-')<<endl;
    setcolor(10);
    for(int i=0;i<tn;i++){
    if(tran[i][1]==arr[currentuser].account||tran[i][3]==arr[currentuser].account ){
    cout<<left<<setw(10)<<count+1<<setw(30)<<tran[i][0]<<setw(25)<<tran[i][1]<<setw(25)<<tran[i][2]<<setw(25)<<tran[i][3]<<setw(17)<<tran[i][4]<<setw(8)<<tran[i][5]<<endl;
    foundtransaction=true;
    count++;
    }
  }
}
    if(!foundtransaction){
        setcolor(4);
        cout<<"YOU HAVE NO TRANSACTION HISTORY.\n";
        return;
        setcolor(7);
    }
}
//-------admin switches-----//
void adminswitch(user *arr,string account ,string pin,string inuser,string pass,string tran[][6],string cnic,string choice,string name,bills *billing,string id){
    bool resadmin=true;
    int choiceadmin;
        if(adminlogin()){
        pausescreen();
        while(resadmin){
        adminmenu();
        setcolor(14);
        cout<<"ENTER THE ABOVE OPTIONS:";
        setcolor(7);
        cin>>choiceadmin;
        switch(choiceadmin){
        case 1:
        adduser(arr,account,pin,cnic);
        pausescreen();
        break;
        case 2:
        addbill(billing);
        pausescreen();
        break;
        case 3:
        viewbill(billing);
        pausescreen();
        break;
        case 4:
        updatebillamount(billing,id);
        pausescreen();
        break;
        case 5:
        updateuser(arr,account,pin,tran,choice,name);
        pausescreen();
        break;
        case 6:
        deleteuser(arr,account,choice,name);
        pausescreen();
        break;
        case 7:
        viewuser(arr);
        pausescreen();
        break;
        case 8:
        viewblockuser(arr);
        pausescreen();
        break;
        case 9:
        searchuser(arr,account,choice,name);
        pausescreen();
        break;
        case 10:
        resadmin=false;
        system("cls");
        break;
        default:
        setcolor(4);
        cout<<">>ENTER VALID OPTIONS.\n";
        
        setcolor(7);
                }  
            }
        }
        else{
        setcolor(4);
        cout<<"WRONG PASSWORD AND USERNAME.\n";
        setcolor(7);
        pausescreen();
            }
}
//-----MANAGERSWITCHES-----//
void managerswitch(user *arr,string tran[][6],string account,string choice,string name){
    bool manager=true;
    int choicemanager;
    if(managerlogin()){
    pausescreen();
    while(manager){
    managermenu();
    setcolor(14);
    cout<<"ENTER THE ABOVE OPTIONS:";
    setcolor(7);
    cin>>choicemanager;
    switch(choicemanager){
        case 1:
        viewuser(arr);
        pausescreen();
        break;
        case 2:
        viewalltran(tran);
        pausescreen();
        break;
        case 3:
        searchtransaction(arr,account,tran,choice,name);
        pausescreen();
        break;
        case 4:
        transactionsummary(arr,tran);
        pausescreen();
        break;
        case 5:
        adjustbalance(arr,account,choice,name);
        pausescreen();
        break;
        case 6:
        billvsmoney(tran);
        pausescreen();
        break;
        case 7:
        manager=false;
        system("cls");
        break;
        default:
        setcolor(4);
        cout<<">>ENTER THE VALID OPTIONS.\n";
        setcolor(7);
        }
    }
}
  else
  {
    setcolor(4);
    cout<<"YOU HAVE ENTERED INCORRECT PASSWORD OR USERNAME.\n";
    setcolor(7);
    pausescreen();
  }
}
//-------USER SWITCHES----//
void contactmenuswitch(){
        bool contactmenu=true;
        int contact;
        system("cls");
        while(contactmenu){
        contacctmenu();
        setcolor(14);
        cout<<"ENTER THE ABOVE OPTIONS: ";
        cin>>contact;
        switch(contact){
        case 1:
        helplineno();
        pausescreen();
        break;
        case 2:
        emailsupport();
        pausescreen();
        break;
        case 3:
        contactmenu=false;
        system("cls");
        break;
        default:
        setcolor(4);
        cout<<">>ENTER THE VALID OPTIONS.\n";
        setcolor(7);
            }
        }
    }
void myaccountswitch(user *arr,string pin,string tran[][6],string cnic){
    bool resmyaccount=true;
    int choice;
    while(resmyaccount){//resuser=true
    system("cls");
    myaccountmenu();
    setcolor(14);
    cout<<"Enter the above options: ";
    setcolor(7);
    cin>>choice;
    switch(choice){
    case 1:
    accountdetails(arr);
    pausescreen();
    break;
    case 2:
    pinchange(arr,pin,cnic);
    pausescreen();
    break;
    case 3:
    usertranview(tran,arr);
    pausescreen();
    break;
    case 4:
    resmyaccount=false;
    system("cls");
    break;
    default:
    setcolor(4);
    cout<<"ENTER THE VALID OPTIONS.\n";
    setcolor(7);
    }
    }  
}
//----------------------main user switch------------------//
void userswitch(user *arr,string pin,string account,string tran[][6],bills *billing,string cnic,string choice,string name){
    bool resuser=true;
    int choiceuser;
  if(userlogin(arr,pin,account)){
    pausescreen();
    while(resuser){
    usermenu();
    setcolor(14);
    cout<<"ENTER THE ABOVE OPTIONS:";
    setcolor(7);
    cin>>choiceuser;
    switch(choiceuser){
        case 1:
        moneyTRANSFER(arr,account,tran,choice,name);
        pausescreen();
        break;
        case 2:
        billTRANSFER(billing,arr,tran);
        pausescreen();
        break;
        case 3:
        contactmenuswitch();
    
        break;
        case 4:
        myaccountswitch(arr,pin,tran,cnic);
        
        break;
        case 5:
        resuser=false;
        break;
        default:
        setcolor(4);
        cout<<"ENTER THE VALID OPTIONS.\n";
        setcolor(7);
                }
            }
        }
    }
 
int main() {
    bills *billing;
    billing =new bills[sizeofbill];

    string account,id, pin,cnic,choice,name,inusername,inpass;
    int choiceofmainmenu;
    
    string (*tran)[6];
    tran=new string[sizeoftran][6];
    if(tn==sizeoftran){
        int newsize;
        newsize=sizeoftran+100;
        string (*temp)[6]=new string[newsize][6];
        for(int i=0;i<sizeoftran;i++){
            for(int j=0;j<6;j++){
                temp[i][j]=tran[i][j];
            }
        }
        delete[]tran;
        tran=temp;
        sizeoftran=newsize;

    }
    user *arr;
    arr=new  user[sizex];
    system("cls");
    loading();
    system("cls");
    while(true){
    header();
    takingfromfile(arr);
    takingtranfile(tran);
    loadbill(billing);
    mainmenu();
    setcolor(14);
    cout<<"ENTER ABOVE OPTIONS: ";
    setcolor(7);
    cin>>choiceofmainmenu;
    switch(choiceofmainmenu){
        case 1:
        adminswitch(arr,account,pin,inusername,inpass,tran,cnic,choice,name,billing,id);
        break;
        case 2:
        managerswitch(arr,tran,account,choice,name);
        break;
        case 3:
        userswitch(arr,pin,account,tran,billing,cnic,choice,name);
        pausescreen();
        break;
        case 4:
        mainguide();
        break;
        case 5:
        exit(0);
        default:
        setcolor(4);
        cout<<"ENTER THE VALID OPTIONS.\n";
        setcolor(7);
        }
    }
    delete [] tran;
    delete []billing;
    delete[]arr;
    return 0;
}