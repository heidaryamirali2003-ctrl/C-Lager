#include<iostream>
#include<iomanip>
#include<string>
#include<stdexcept>

using namespace std;


class Produkt{
    private:
        int nummer;
        string name;
        double preis;
        int menge;
    public:
        Produkt(){
            nummer = 0;
            name = "";
            preis=0.0;
            menge=0;
        }
        Produkt(int n,string na, double p, int m):nummer(n),name(na),preis(p),menge(m){
            if(m<0 || p<0 || n<0){
                throw invalid_argument("Preis,Menge und Nummer mussen Positiv sein.");
                preis = 0;
                menge = 0;
                nummer = 0;
            }
        }
        ~Produkt(){}



        int get_nummer(){return nummer;}
        string get_name(){return name;}
        double get_preis(){return preis;}
        int get_menge(){return menge;}

        void set_nummer(int n){
            if(n<0){
                throw invalid_argument("Nummer muss Positiv sein.");
            nummer = 0;

            }
            else{nummer = n;}

        }
        void set_name(string na){name = na;}
        void set_preis(double p){
            if(p<0){
                throw invalid_argument("Preis,Menge und Nummer mussen Positiv sein.");
                preis=0;
            } else{preis = p;}
        }
        void set_menge(int m){
            if(m<0){
                throw invalid_argument("Preis,Menge und Nummer mussen Positiv sein.");
                menge = 0;
            } else{menge = m;}
        }


        void input(){
            int n;
            string na;
            double p;
            int m;
            do{
            cout<<"Artikelnummer: ";
            cin>>n;
            cin.ignore();
            } while(n<=0);
            nummer =n;


            cout<<"Artikelname: ";
            getline(cin,na);
            name = na;

            do{
            cout<<"Artikelpreis: ";
            cin>>p;
            cin.ignore();
            }while(p<=0);
            preis = p;

            do{
            cout<<"Artikelmenge: ";
            cin>>m;
            cin.ignore();
            }while(m<=0);
            menge = m;
        }

        friend ostream& operator<<(ostream& os, const Produkt& p);
        friend Produkt operator+(const Produkt& p1,const Produkt& p2);

};
ostream& operator<<(ostream& os, const Produkt& p){
    os<<"["<<p.nummer<<"] "<<p.name<<" | "<<p.menge<<" Stk. | "<<fixed<<setprecision(2)<<p.preis<<" EUR"<<endl;

    return os;
}

Produkt operator+(const Produkt& p1,const Produkt& p2){
    if(p1.nummer!=p2.nummer){
        throw invalid_argument("Artikeln passen nicht zusammen!");

    }
    else{
        return Produkt(p1.nummer,p1.name,p1.preis,p1.menge+p2.menge);
    }
}

class Lager{
    private:
        Produkt *produkte;
        int anz;
    public:
        Lager();
        Lager(const Produkt* list, int n);
        ~Lager();

        Lager(const Lager& other);
        Lager& operator=(const Lager& other);

        void einfugen(const Produkt& p);

        void verkaufen(int n, int m);
        void print();
};
Lager::Lager(){
    anz = 0;
}
Lager::Lager(const Produkt* list,int n){
    if(n<0 || list==nullptr){
        throw invalid_argument("Nullptr oder menge problem");
        anz = 0;
        produkte=new Produkt[0];
        } else{
            anz = n;
            produkte = new Produkt[anz];
            for(int i = 0; i<anz;i++){
                produkte[i]=list[i];
            }
        }
}
Lager::~Lager(){
    delete[] produkte;
}

Lager::Lager(const Lager& other){
    anz=other.anz;
    produkte=new Produkt[anz];
    for(int i=0; i<anz;i++){
        produkte[i]=other.produkte[i];
    }
}

Lager& Lager::operator=(const Lager& other){
    if(this==&other){return *this;}
    Produkt* temp = new Produkt[other.anz];
    for(int i = 0; i<other.anz;i++){
        temp[i]=other.produkte[i];
    }
    delete[] produkte;
    produkte=temp;
    anz = other.anz;
    return *this;
}

void Lager::einfugen(const Produkt& p){
    if(anz==1 ){
        produkte[0]=p;
        return;
    }
    Produkt* temp = new Produkt[anz+1];
    for(int i=0; i<anz; i++){
        temp[i] = produkte[i];
    }
    temp[anz]=p;
    delete[] produkte;
    produkte = temp;
    anz++;
}

int main(){

    Produkt p1(106,"Tastatur",29.9,12);
    Produkt p2;
    p2.input();


    try{
        cout<<p1+p2;
    } catch(const exception& e){ cout<<"Fehler: "<<e.what()<<endl;}



    return 0;
}
