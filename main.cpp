#include <iostream>
#include <vector>
#include <fstream>
using namespace std;
 class newClase{
    int id;
    string name;
   
};
struct stClient{
    string accountNumber;
    string pin;
    string name;
    string phone;
    double balance;
};
stClient client;
void showATM();
void login();
enum enATM{
    eQuickWithdraw = 1,eNormalWithdraw = 2,eDeposit = 3
    ,eCheckBalance = 4,eLogout = 5
};
vector<string> splaitString(string text){
    short pos;
    string word,delim = "#//#";
    vector <string> vString;
    while((pos=text.find(delim))!=text.npos){
        word = text.substr(0,pos);
        if(word!=""){
            vString.push_back(word);
        }
        text = text.erase(0,pos+delim.length());
    }
    if(text!="")
        vString.push_back(text);

    return vString;
}
string joinString(stClient client){
    string text;
    text =client.accountNumber+"#//#";
    text +=client.pin+"#//#";
    text +=client.name+"#//#";
    text +=client.phone+"#//#";
    text += to_string(client.balance);

    return text;
}
stClient convertLineToRecord(string line){
    stClient client;
    vector<string> vClient = splaitString(line);
    client.accountNumber = vClient[0];
    client.pin = vClient[1];
    client.name = vClient[2];
    client.phone = vClient[3];
    client.balance = stod(vClient[4]);
    return client;
}
vector<stClient> readFile(){
    vector<stClient> vClient;
    fstream file;
    file.open("clients.txt",ios::in);
    if(file.is_open()){
        stClient client;
        string line;
        while(getline(file,line)){
            client = convertLineToRecord(line);
            vClient.push_back(client);
        }
        file.close();
    }
    return vClient;
}
void saveInFile(vector<stClient> vClient){
    fstream file;
    file.open("clients.txt",ios::out);
    if (file.is_open())
    {
        for (stClient &sClient : vClient)
        {
            file<<joinString(sClient)<<endl;
        }
        file.close();
    }
}
void RefreashFile(vector<stClient> &vClient){
    for (stClient &i : vClient)
    {
        if (client.accountNumber==i.accountNumber){
            i = client;
            saveInFile(vClient);
            return;
        }
    }
}
void GoBackToMainMenue(){
    cout<<"Press any key to go back to main menue...";
    system("pause>0");
    showATM();
}
bool IsFound(string accountNumber,string PIN,vector<stClient> vClient,stClient &client){
    for(stClient S:vClient){
        if(S.accountNumber==accountNumber&&S.pin==PIN){
            client = S;
            return true;
        }
    }
    return false;
}
void performanceTransaction(short amount){
         vector<stClient> vClient  = readFile();
         char surePerform;
        cout<<"\nAre you sure you want perfrom this transaction ?y/n : ";
        cin>>surePerform;
        if(toupper(surePerform)=='Y'){
        client.balance-=amount;
        RefreashFile(vClient);
        cout<<"\nDone Successfully ,New balance is : "<<client.balance<<endl;
        }
}
void printChooseWithdraw(short option){
    vector<stClient> vClient  = readFile();
    short arr[] = {0,20,50,100,200,400,600,800,1000};
    if(option==9){
        showATM();
        return;
    }
    if (arr[option]>client.balance)
    {
       cout<<"\nThe amount exceeds your balance ,make another choice ."<<endl;
    }
    else{
        performanceTransaction(arr[option]);
        }
}
void QuickWithdrawScreen(){
    system("cls");
    short withdrawOption;
    cout<<"------------------------------------------"<<endl;
    cout<<"\t\tQuick Withdraw Screen"<<endl;
    cout<<"------------------------------------------"<<endl;
    cout<<"\t[1]20\t[2]50"<<endl;
    cout<<"\t[3]100\t[4]200"<<endl;
    cout<<"\t[5]400\t[6]600"<<endl;
    cout<<"\t[7]800\t[8]1000"<<endl;
    cout<<"\t[9]Exit"<<endl;
    cout<<"------------------------------------------"<<endl;
    cout<<"Your balance is : "<<client.balance<<endl;
    cout<<"\nChoose what to withdraw from [1] to [8] : ";
    cin>>withdrawOption;
    printChooseWithdraw(withdrawOption);
}
void  NormalWithdrawScreen(){
    system("cls");
    short withdrawAmount;
    cout<<"------------------------------------------"<<endl;
    cout<<"\t\tNormal Withdraw Screen"<<endl;
    cout<<"------------------------------------------"<<endl;
    do
    {
        cout<<"\nEnter an amount multiple 5's ? ";
        cin>>withdrawAmount;
    } while (withdrawAmount % 5 != 0);
    if (withdrawAmount>client.balance)
    {
       cout<<"\nThe amount exceeds your balance ,make another choice ."<<endl;
    }
    else{
       performanceTransaction(withdrawAmount);
    }
}

void DepositScreen(){
    system("cls");
    short amountDeposit;
    cout<<"------------------------------------------"<<endl;
    cout<<"\t\tDeposit Screen"<<endl;
    cout<<"------------------------------------------"<<endl;
    cout<<"\nEnter an amount you want deposit :";
    cin>>amountDeposit;
    performanceTransaction(amountDeposit*-1);
}

void checkBalanceScreen(){
    system("cls");
    cout<<"------------------------------------------"<<endl;
    cout<<"\t\tBalance Screen"<<endl;
    cout<<"------------------------------------------"<<endl;
    cout<<"\nYour balance is : "<<client.balance<<endl;
}
void chooseOption(enATM option){
    switch (option)
    {
    case enATM::eQuickWithdraw:{
        QuickWithdrawScreen();
        GoBackToMainMenue();
        break;
    }
    case enATM::eNormalWithdraw:{
        NormalWithdrawScreen();
        GoBackToMainMenue();
        break;
    }
    case enATM::eDeposit:{
        DepositScreen();
        GoBackToMainMenue();
        break;
    }
    case enATM::eCheckBalance:{
        checkBalanceScreen();
        GoBackToMainMenue();
        break;
    }
    case enATM::eLogout:{
        login();
        break;
    }
    default:
        break;
    }
}
void showATM(){
    system("cls");
    short option;
    cout<<"------------------------------------------"<<endl;
    cout<<"\t\tATM Main Menue Screen"<<endl;
    cout<<"------------------------------------------"<<endl;
    cout<<"\t[1]Quick Withdraw"<<endl;
    cout<<"\t[2]Normal Withdraw"<<endl;
    cout<<"\t[3]Deposit"<<endl;
    cout<<"\t[4]check Balance"<<endl;
    cout<<"\t[5]logout"<<endl;
    cout<<"------------------------------------------"<<endl;
    cout<<"Choose what do want to do [1 to 5 ] ? ";
    cin>>option;
    chooseOption((enATM)option);
}
void login(){
    vector<stClient> vClient = readFile();
    string accountNumber,Pin;
    bool loop = false;
    do{
            system("cls");
    cout<<"------------------------------------------"<<endl;
    cout<<"\t\tlogin Screen"<<endl;
    cout<<"------------------------------------------"<<endl;
    if(loop){
        cout<<"Invalid Account Number/Pin "<<endl;
    }
    cout<<"\nEnter Account Number : ";
    cin>>accountNumber;
    cout<<"Enter a Pin : ";
    cin>>Pin;
    loop = !IsFound(accountNumber,Pin,vClient,client);
    }while(loop);
    showATM();
}
int main()
{
    
    login();
    return 0;
}
