#include<iostream>
#include<fstream>

using namespace std;

const int max_products=100;

class Product{
    private:
        string name;
        float price;
        int id;
        int quantity;
    public:
        Product(string a=" ", float b=0.0, int c=0, int d=0): name(a), price(b), id(c), quantity(d){}

        virtual void input(){
            cout<<endl;
            cout<<"\n=====================================\n";
            cout<<"           PRODUCT DETAILS            \n";
            cout<<"=====================================\n";
            cout<<"Enter ID : ";
            cin>>id;
            cout<<"Enter Name : ";
            cin>>name;
            cout<<"Enter Price : ";
            cin>>price;        
            cout<<"Enter Quantity : ";
            cin>>quantity;
        }

        virtual void showDetails(){
            cout<<endl;
            cout<<"Product ID : "<<id<<endl;
            cout<<"Name       : "<<name<<endl;
            cout<<"Price      : "<<price<<"$"<<endl;
            cout<<"Quantity   : "<<quantity<<endl;
        }

        int getId(){
            return id;
        }
        string getName(){ 
            return name; 
        }
        float getPrice(){
            return price;
        }
        int getQuantity() {
            return quantity;
        }
        virtual string getExpiryDate() const {
            return "";
        }
        virtual string getWarranty() const {
            return "";
        }


        virtual void display()
        {
            cout<<getId()<<"\t"<<getName()<<"\t"<<getPrice()<<"$"<<"\t"<<getQuantity()<<"\t     -"<<"\t\t   -";
        }

     virtual ~Product() {}

    bool operator>(const Product& other) const
    {
        return this->id > other.id;
    }

};

class DairyProducts: public Product{
    private:
        string expiryDate;
    public:
       DairyProducts():Product() {}

        void input() override{
            Product::input();
            cin.ignore();
            cout<<"Enter Expiry Date (DD-MM-YY) : ";
            getline(cin, expiryDate);
        }

        void showDetails() override{
            Product::showDetails();
            cout<<"Expiry date : "<<expiryDate<<endl;
        }
        void display() override {
            cout<<getId()<<"\t"<<getName()<<"\t"<<getPrice()<<"$"<<"\t"<<getQuantity()<<"\t "<<expiryDate<<"\t   -";
        }
        string getExpiryDate() const override {
            return expiryDate;
        }


};
class ElectronicProduct: public Product{
    private:
        int warranty;
    public:
        ElectronicProduct():Product() {}

        void input() override{
            Product::input();
            cout<<"Enter Warranty (Months) : ";
            cin>>warranty;
        }

        void display() override {
            cout<<getId()<<"\t"<<getName()<<"\t"<<getPrice()<<"$"<<"\t"<<getQuantity()<<"\t     -"<<"\t\t"<<warranty<<" months";
        }

        void showDetails() override{
            Product::showDetails();
            cout<<"Warranty (Months) : "<<warranty<<endl;
        }
        string getWarranty() const override {
            return to_string(warranty) + " months";
        }   

};


class Inventory{
    protected:
        Product *products[max_products];
        int count;
    public:
    Inventory():count(0) {
        for (int i=0; i<max_products; i++)
        {
             products[i] = nullptr;
        }
    }

    virtual ~Inventory() {
        for (int i=0; i<count; i++) {
            delete products[i];
        }
    }

    void additem()
    {
        cout<<"\n=====================================\n";
        cout<<"              ADD ITEM                 \n";
        cout<<"=====================================\n";

        char choiceAgain;

        do {

        if (count >= max_products) 
        {
            cout << "Inventory is Full !!!\n";
            return;
        }
        
            Product* p = nullptr;
            int choice=0;
            cout<<endl;
            cout<<"Do you want to Add :"<<endl;
            cout<<endl;
            cout<<"1. Normal Product \n2. Diary Product \n3. Electronic Product \n";
            cout<<endl;
            cout<<"Enter : ";
            cin>>choice;
            switch(choice)
            {
                case 1:
                {
                    p=new Product;
                    break;
                }
                case 2:
                {
                    p=new DairyProducts;
                    break;
                }
                case 3:
                {
                    p=new ElectronicProduct;
                    break;
                }
                default:
                {
                    cout<<"Invalid Choice !!!\n";
                    continue;
                }
            }
            p->input();
            products[count++] = p;
            cout<<endl;
            cout<<"Product is added!!! \n";

            cout<<endl;
            cout<<"Do You Want To Add Another Product? (Y/N) : ";
            cin>>choiceAgain;

    } 
        while (choiceAgain == 'y' || choiceAgain == 'Y');
};
    

    void viewItems() {
    cout<<"\n=========================================================\n";
    cout<<"                        VIEW ITEMS               \n";
    cout<<"=========================================================\n";

    if (count==0) {
        cout << "Inventory is Empty!!!\n";
        return;
    }
    cout<<"ID\tName\tPrice\tQty\tExpiry Date\tWarranty\n";
    cout<<"---------------------------------------------------------\n";
    for (int i=0; i<count; i++) {
        products[i]->display();
        cout<<endl;
    }
    }

    void removeItem(){
         cout<<"\n=====================================\n";
        cout<<"              REMOVE ITEM                 \n";
        cout<<"======================================\n";
        if(count==0)
        {
            cout<<"Inventory is Empty \n";
            return;
        }
        else 
        {
            int remID;
        cout<<"Enter Product ID you want to remove :\n";
        cin>>remID;
         bool found=false;
        for (int i=0; i<count; i++) {
            if (products[i]->getId()==remID) {
                delete products[i];
                for (int j = i; j < count - 1; j++) {
                    products[j]=products[j + 1];
                }
                products[count-1]=nullptr;
                count--;
                found=true;
                cout << "Product removed." << endl;
                break;
            }
        }
        if (!found) {
            cout<<"Product not found.\n";
        }
        }
    }

    void searchProduct(){
         cout<<"\n======================================\n";
        cout<<"              SEARCH ITEM                 \n";
        cout<<"======================================\n";
        if(count==0)
        {
            cout<<"Inventory is Empty \n";
            return;
        }
        else 
        {
            int searchID;
        cout<<"Enter Product ID you want to find : ";
        cin>>searchID;
        bool found=false;
        for(int i=0; i<count; i++){
            if(products[i]->getId()==searchID)
            {
                 products[i]->showDetails();
                 found=true;
                 break;
            }
        }
        if(!found){
            cout<<"Product not found\n";
        }
      }
    }

    void updateItem() {
         cout<<"\n=====================================\n";
        cout<<"              UPDATE ITEM                 \n";
        cout<<"======================================\n";
    if(count==0){
        cout << "Inventory is empty.\n";
        return;
    }
    int updateID;
    cout<<"Enter Product ID to update: ";
    cin>>updateID;
    bool found = false;
    for (int i = 0; i <count; i++) {
        if (products[i]->getId()==updateID) {
            cout<<"Product found. Enter new details:\n";
            products[i]->input();
            found = true;
            cout<<"Product updated.\n";
            break;
        }
    }
    if (!found){
        cout << "Product not found.\n";
    }
}
   void generateReport() {
    ofstream outfile("Report.txt");
    if (!outfile) {
        cout << "Error opening file for writing.\n";
        return;
    }
    outfile<<endl;
    outfile<<"================= INVENTORY REPORT =====================\n";
    outfile<<"ID\tName\tPrice\tQty\tExpiry Date\tWarranty\n";
    outfile<<"--------------------------------------------------------\n";
    for (int i = 0; i < count; i++) {
        outfile <<products[i]->getId()<<"\t"
                <<products[i]->getName()<<"\t"
                <<products[i]->getPrice()<<"$"<<"\t"
                <<products[i]->getQuantity()<<"\t"
                <<" "<<products[i]->getExpiryDate()<<""
                <<"\t\t"<<products[i]->getWarranty()<<"\n";
    }
    outfile.close();
    cout<<endl;
    cout << "Report Saved Successfully!\n";
    }


    void printReport(){
        ifstream infile("Report.txt");
        if (!infile){
            cout<<"Error! Please Generate A Report First."<<endl;
            return;
        }
        string line;
        while (getline(infile, line)) {
            cout<<line<<endl;
        }
        infile.close();
    }

    void sortItems() {
        cout<<"\n=====================================\n";
        cout<<"              SORTING ITEMS               \n";
        cout<<"======================================\n";
    if (count==0) {
        cout<<"Inventory is empty...\n";
        return;
    }

    int choice;
    cout<<"\nSort by:\n";
    cout<<"1. ID\n";
    cout<<"2. Price\n";
    cout<<"3. Quantity\n";
    cout<<"Enter your choice : ";
    cin>>choice;

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            bool shouldSwap = false;

            switch (choice) {
                case 1:
                    shouldSwap = (*products[j]) > (*products[j + 1]);
                    break;
                case 2:
                    shouldSwap = products[j]->getPrice() > products[j + 1]->getPrice();
                    break;
                case 3:
                    shouldSwap = products[j]->getQuantity() > products[j + 1]->getQuantity();
                    break;
                default:
                    cout << "Invalid choice.\n";
                    return;
            }

            if (shouldSwap) {
                Product* temp = products[j];
                products[j] = products[j + 1];
                products[j + 1] = temp;
            }
        }
    }
    cout<<endl;
    cout << "Products sorted successfully.\n\n";
    }
};
class User {
protected:
    string username;
    string password;
    Inventory* inventory;
public:
    User(string u,string p,Inventory* inv) :username(u),password(p),inventory(inv) {}
    virtual ~User() {}
    virtual bool login() {
        string u, pass;
        cout<<"Username: ";
        cin>>u;
        cout<<"Password: ";
        cin>>pass;
        if(u==username && pass==password) {
            cout<<"Login successful.\n";
            return true;
        }
        else {
            cout << "Login failed !!!\n";
            return false;
        }
    }
    virtual void showMenu() = 0;
};
class AdminUser :public User {
public:
    AdminUser(string u,string p,Inventory* inv) :User(u, p, inv){}
    void showMenu() override {
        int choice;
        do {
            system("cls");
            cout<<"\n==== Admin Menu ====\n";
            cout<<"1. Add Item\n";
            cout<<"2. View Items\n";
            cout<<"3. Update Item\n";
            cout<<"4. Remove Item\n";
            cout<<"5. Search Product\n";
            cout<<"6. Sort Items\n";
            cout<<"7. Generate Report\n";
            cout<<"8. Print Report\n";
            cout<<"9. Logout\n";
            cout<<"Enter choice: ";
            cin>>choice;
            switch (choice) {
            case 1:
            {
                inventory->additem();
                break;
            }
            case 2:
            {
                 inventory->viewItems(); 
                 break;
            }
            case 3:
            {
                inventory->updateItem(); 
                break;
            }
            case 4:
            {
                inventory->removeItem(); 
                break;
            }
            case 5:
            {
                 inventory->searchProduct(); 
                 break;
            }
            case 6:
            {
                 inventory->sortItems();
                 break;
            }
            case 7:
            {
                 inventory->generateReport(); 
                 break;
            }
            case 8:
            {
                 inventory->printReport(); 
                 break;
            }
            case 9:
            {    
                cout<<endl;
                cout<<"Logging out!!!\n"; 
                break;
            }
            default:
            {
                 cout<<"Invalid choice.\n";
            }
        }
        cout<<endl;
        system("pause");
    } while (choice != 9);
}
};

class ManagerUser : public User {
public:
    ManagerUser(string u,string p,Inventory* inv) :User(u, p, inv) {}
    void showMenu() override {
        int choice;
        do {
            system("cls");
            cout<<"\n==== Manager Menu ====\n";
            cout<<"1. Add Item\n";
            cout<<"2. View Items\n";
            cout<<"3. Logout\n";
            cout<<"Enter choice: ";
            cin>>choice;

            switch (choice) {
            case 1:
            { 
                inventory->additem();
                 break;
            }
            case 2:
            { 
                inventory->viewItems();
                 break;
            }
            case 3:
            {
                 cout<<"Logging out...\n"; 
                 break;
            }
            default:
            {
                 cout<<"Invalid choice.\n";
            }
        }   
            cout<<endl;
            system("pause");
        }   while (choice != 3);
    }
};

class ViewerUser : public User {
public:
    ViewerUser(string u, string p, Inventory* inv) : User(u, p, inv) {}
    void showMenu() override {
        int choice;
        do {
            system("cls");
            cout<<"\n==== Viewer Menu ====\n";
            cout<<"1. View Items\n";
            cout<<"2. Search Product\n";
            cout<<"3. Logout\n";
            cout<<"Enter choice: ";
            cin>>choice;
            switch (choice) {
            case 1:
            {
                 inventory->viewItems();
                  break;
            }
            case 2:
            { 
                inventory->searchProduct();
                 break;
            }
            case 3:
            {
                 cout<<"Logging out\n";
                  break;
            }
            default:
            {
                 cout<<"Invalid choice.\n";
            }

        }
            cout<<endl;
            system("pause");
    }       while(choice != 3);
}   
};

int main() {
    Inventory iNV;
    AdminUser admin("admin","admin123", &iNV);
    ManagerUser manager("manager","manager123", &iNV);
    ViewerUser viewer("viewer","viewer123",&iNV);
    User* currentUser = nullptr;
     cout<<"\n===============================================\n";
        cout<<"     Welcome to Inventory Management System     \n";
        cout<<"===============================================\n";
    while (true) {
        cout<<"\nLogin as:\n1. Admin\n2. Manager\n3. Viewer\n4. Exit\n";
        int roleChoice;
        cout<<"Choose : ";
        cin>>roleChoice;
        if (roleChoice==4) {
            cout<<"Exiting program...\n";
            break;
        }
        string usernameInput, passwordInput;
        cout<<"\n==================================\n";
        cout<<"              LOGIN            \n";
        cout<<"==================================\n";
        cout<<endl;
        cout<<"Enter Username: ";
        cin>>usernameInput;
        cout<<"Enter Password: ";
        cin>>passwordInput;
        bool loggedIn = false;
        switch (roleChoice){
        case 1:
        {
            if (usernameInput == "admin" && passwordInput == "admin123") {
                currentUser = &admin;
                loggedIn = true;
            }
            break;
        }
        case 2:
        {
            if (usernameInput == "manager" && passwordInput == "manager123") {
                currentUser = &manager;
                loggedIn = true;
            }
            break;
        }
        case 3:
        {
            if (usernameInput == "viewer" && passwordInput == "viewer123") {
                currentUser = &viewer;
                loggedIn = true;
            }
            break;
        }
        default:
        {
            cout << "Invalid choice.\n";
            continue;
        }
        }
        if (loggedIn) {
            currentUser->showMenu();
        }
        else {
            cout<<"Invalid username or password.\n";
        }
    }
    return 0;
}