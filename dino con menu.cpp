#include <iostream>
#include <string>
#include <cstdlib>

#ifdef _WIN64
	#include <windows.h>
#elifdef __unix__
	#include<unistd.h>
#endif

using namespace std;

void _clear(){
	#ifdef _WIN64
		system("cls");
	#elifdef __unix__
		system("clear");
	#endif
}
void _sleep(int ms){
	#ifdef _WIN64
		Sleep(ms);
	#elifdef __unix__
		usleep(ms*1000);
	#endif
}

struct Nodo{
	bool ostacolo;
	Nodo* next;
};

struct Dino{
	int positon;
	float velocity;
};

Nodo* testaListOstacoli=nullptr;
Nodo* fondoListOstacoli=nullptr;
int distanceFromLastObs=0;
int gravityAcc=9.8;

bool vuota(){
	return testaListOstacoli==nullptr;
}
void accoda(bool x){
	Nodo* nuovo=new Nodo;
	nuovo->ostacolo=x;
	nuovo->next=nullptr;
	if(vuota()){
		testaListOstacoli=nuovo;
	}else{
		fondoListOstacoli->next=nuovo;
	}
	
	fondoListOstacoli=nuovo;
}
void estrai(){
	Nodo* daTogliere=testaListOstacoli;
	testaListOstacoli=testaListOstacoli->next;
	if(testaListOstacoli==nullptr){ 
		fondoListOstacoli=nullptr;
	}
	delete daTogliere;
}

void prepareLevel(){
	for(int i=0; i<20+1; i++){ //+1 bc genOstacoli chiama estrai all inizio;	
		accoda(false);
	}
}
void genOstacoli(){
	estrai();
	if(rand()%(40-distanceFromLastObs)==0){
		distanceFromLastObs=0;
		accoda(true);
	}else{
		accoda(false);
		distanceFromLastObs++;
	}
}

void renderFrame(){
	genOstacoli();
	for(int i=0; i<5; i++){
		cout<<endl;
	}
	for(int i=0; i<3; i++){
		Nodo* p=testaListOstacoli;
		string line="";
		while(p){
			if(p->ostacolo){
				line+="##";
			}
			else line+="  ";
			p=p->next;
		}
		cout<<line<<"\n";
	}
}


int main(){

   cout << " ____   _                 " << endl;
    cout << "|  _ \\ (_) _ __    ___    " << endl;
    cout << "| | | || || '_ \\  / _ \\   " << endl;
    cout << "| |_| || || | | || (_) |  " << endl;
    cout << "|____/ |_||_| |_| \\___/   " << endl;

for(int i=0; i<8;i++){
   cout<<endl;
}

cout<<"benvenuto"<<endl;
cout<<endl;
cout<<"1) Gioca"<<endl;
cout<<"2) Esci"<<endl;
int j=0;
cin>>j;

switch(j){
  case 1:
    _clear();

        for(int i=0; i<20+1; i++){ //+1 bc genOstacoli chiama estrai all inizio;	
		accoda(false);
	}
	while(true){
		renderFrame();
		cout<<"distanceFromLastObs: "<<distanceFromLastObs<<endl;
		_sleep(500);
		_clear();
	}
 break;

case 2: 
    break;

	
 }
}