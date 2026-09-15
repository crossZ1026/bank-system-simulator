#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;
int current_day = 1;
class account {
protected:
    string password;
    double balance;
    string account_number;
public:
    account(string ID,string pass, double balan):account_number(ID),password(pass),balance(balan){
        cout<<"account has been created successfully.\n";
    }
    
    bool check_pass(string pass){
        if(pass == password)return true;
        else return false;
    }
    string get_account_number(){
        return account_number;
    }
    virtual void deposit(double x) {
        balance += x;
        cout<<"deposit successful, ";
        display_balance();
    }
    virtual void withdraw(double x) {
        if(balance>=x) {
            balance -= x;
            cout<<"withdraw successful, ";
            display_balance();
        }
        else cout<<"insufficient balance\n";
    }
    void display_balance() {
        cout<<"account balance: "<<fixed<<setprecision(3)<<balance<<endl;
    }
    virtual void apply_interest(){}
    virtual ~account(){
        cout<<account_number<<" has been deleted successfully.\n";
    }
};
class SavingAccount:public account {
private:
    double interest_rate = 0.02;
public:
    SavingAccount(string ID,string pass,double balan):account(ID,pass,balan){
        cout<<"Saving account ";
    }
    void apply_interest() override {
        balance += balance * (interest_rate/365.0);
    }
    ~SavingAccount(){}
};
class FixedAccount:public account {
private:
    double interest_rate = 0.03;
    int maturity_date;
public:
    FixedAccount(string ID,string pass,double balan,int mat_d):account(ID,pass,balan){
        maturity_date = mat_d;
        cout<<"Fixed account ";
    }
    bool check_maturity() {
        if(current_day >= maturity_date)return true;
        else return false;
    }
    void apply_interest() override{
        if(check_maturity()){
            balance += balance * interest_rate;
            interest_rate = 0.02/365.0;
            return;
        }
    }
    void withdraw(double x) override {
        if(!check_maturity()){
            cout<<"withdraw failed: account has not matured yet.\n";
            return;
        }
        account::withdraw(x);
    }
    void deposit(double x) override{
        if(!check_maturity()){
            cout<<"deposit failed: account has not matured yet.\n";
            return;
        }
        account::deposit(x);
    }
    ~FixedAccount(){}
};
class User{
    protected:
        vector<account*> account_list;
    public:
        account* login(string input_acc,string input_pass){
            for(account* acc : account_list){
                if(acc->get_account_number()==input_acc&&acc->check_pass(input_pass)==true){
                    cout<<"login successful.\n";
                    return acc;
                }
            }
            cout<<"login failed: incorrect account or password.\n";
            return nullptr;
        }
        void deposit(account* NowAcc,double amount){
            NowAcc -> deposit(amount);
        }
        void withdraw(account* NowAcc,double amount){
            NowAcc -> withdraw(amount);
        }
        virtual ~User(){
            for(account* acc : account_list){
                delete acc;
            }
            account_list.clear();
        }
};
class Admin:public User{
    public:
        void create_account(string ID,string pass,string account_type){
            double amount;
            if(account_type == "FixedAccount"){
                int Time;
                cout<<"please enter the desired deposit amount and time.\namount:";
                cin>>amount;
                cout<<"time:";
                cin>>Time;
                account* ptr = new FixedAccount(ID,pass,amount,Time);
                account_list.push_back(ptr);
            }
            else if(account_type == "SavingAccount"){
                cout<<"please enter the desired deposit amount:";
                cin>>amount;
                account* ptr = new SavingAccount(ID,pass,amount);
                account_list.push_back(ptr);
            }
            else cout<<"account create fail: account type error.\n";
        }
        void deleted_account(string ID){
            for(auto it = account_list.begin();it!=account_list.end();++it){
                if((*it)->get_account_number() == ID){
                    delete *it;
                    account_list.erase(it);
                    return;
                }
            }
            cout<<"delete account failed: target account not find.\n";
            return;
        }
        vector<account*>& get_list(){
            return account_list;
        }
};
class BankSystem{
    private:
        Admin* super_admin;
    public:
        BankSystem(){
            super_admin = new Admin();
        }
        Admin* get_login(){
            return super_admin;
        }
        void next_day(){
            cout<<"________________"<<current_day<<"day complete._____________________\n";
            current_day++;
            for(account* acc : super_admin->get_list()){
                acc-> apply_interest();
            }
        }
        ~BankSystem(){
            delete super_admin;
        }
};
int main() {
    cout << fixed << setprecision(3);
    BankSystem System;
    Admin* admin = System.get_login();
    account* current_account = nullptr;
    string command;
    cout<<"welcome to this bank simulator. use command or enter --help to get help.\n";
    while(cout<<"> ",cin>>command){
        if(command == "bye"){
            cout<<"simulator off, bye!\n";
            return 0;
        }
        else if(command == "whoami"){
            cout<<"super_admin\n";
        }
        else if(command == "ls"){
            for(account* acc : admin->get_list()){
                cout<<acc->get_account_number()<<endl;
            }
            cout<<"print complete.\n";
        }
        else if(command == "create-account"){
            string ID,type,pass;
            cout<<"account number: ";
            cin>>ID;
            cout<<"password: ";
            cin>>pass;
            cout<<"account type(SavingAccount/FixedAccount): ";
            cin>>type;
            admin->create_account(ID,pass,type);
        }
        else if(command == "login"){
            string ID,pass;
            cout<<"account: ";
            cin>>ID;
            cout<<"password: ";
            cin>>pass;
            current_account = admin->login(ID,pass);
        }
        else if(command == "logout"){
            current_account = nullptr;
        }
        else if(command == "check-balance"){
            if(current_account==nullptr){
                cout<<"error: account didn't login.\n";
            }
            else current_account->display_balance();
        }
        else if(command == "deposit"){
            if(current_account==nullptr){
                cout<<"error: account didn't login.\n";
            }
            else{
                double amo;
                cout<<"deposit amount: ";
                cin>>amo;
                current_account->deposit(amo);
            }
        }
        else if(command == "withdraw"){
            if(current_account==nullptr){
                cout<<"error: account didn't login.\n";
            }
            else{
                double amo;
                cout<<"withdraw amount: ";
                cin>>amo;
                current_account->withdraw(amo);
            }
        }
        else if(command == "delete-account"){
            if(current_account!=nullptr){
                cout<<"error: please logout first.\n";
            }
            else{
                string ID;
                cout<<"account number: ";
                cin>>ID;
                admin->deleted_account(ID);
            }
        }
        else if(command == "next-day"){
            System.next_day();
        }
        else if(command == "status"){
            cout<<"current day: "<<current_day<<endl;
            if(current_account==nullptr)cout<<"not login account.\n";
            else cout<<"current account: "<<current_account->get_account_number()<<endl;
        }
        else if(command == "--help"){
            cout<<"command              funtion\n\n";
            cout<<"  whoami              check username\n";
            cout<<"  ls                  show all the account\n";
            cout<<"  create-account      create a new account\n";
            cout<<"  login               use account ID and password to login\n";
            cout<<"  logout              logout this account but don't exit\n";
            cout<<"  check-balance       show balance on this account\n";
            cout<<"  deposit             deposit money to this account\n";
            cout<<"  withdraw            withdraw money from this account\n";
            cout<<"  delete-account      delete target account\n";
            cout<<"  next-day            go the next day and count the interest\n";
            cout<<"  status              show current day and login account\n";
            cout<<"  bye                 exit and turn this simulator off\n";
        }
    }
}