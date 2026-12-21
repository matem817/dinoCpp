#include <iostream>
#include <string>
#include <cstdlib>

#ifdef _WIN64
	#include <windows.h>
#else
	#include<unistd.h>
#endif

using namespace std;

const int SCREENWIDTH=80;

void clear_(){
	#ifdef _WIN64
		system("cls");
	#else
		system("clear");
	#endif
}
void sleep_(int ms){
	#ifdef _WIN64
		Sleep(ms);
	#else
		usleep(ms*1000);
	#endif
}

struct Nodo{
	bool ostacolo;
	Nodo* next;
};

struct Dino{
	int positon;
	float velocita;
};

Dino dino={0,0};
Nodo* testaListOstacoli=nullptr;
Nodo* fondoListOstacoli=nullptr;
int distanceFromLastObs=0;
int noObstacle=6;
float gravity=0.7;
int distanza=0;
int bestdistanza=0;
bool gameOver=false;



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
	for(int i=0; i<(SCREENWIDTH/2)+1; i++){ //+1 bc genOstacoli chiama estrai all inizio;
		accoda(false);
	}
	gameOver=true;
	distanza=0;
}
void gameOverLogic() {
	cout<<"GAME OVER!!!"<<endl;
	cout<<"Hai percorso "<<distanza<<" metri"<<endl;
	if (distanza>bestdistanza) {
		cout<<"NEW RECORD!!!"<<endl;
		bestdistanza=distanza;
	}
	cout<<"Record: "<<bestdistanza<<endl;
	cout<<"PRESS ENTER TO CONTINUE\n";
	cin.ignore();
	while (testaListOstacoli) estrai();
	prepareLevel();
}
void genOstacoli(){
	distanza++;
	estrai();
	if(rand()%(50-distanceFromLastObs)==0 && noObstacle<=0){
		distanceFromLastObs=0;
		accoda(true);
		noObstacle=7;
	}else{
		accoda(false);
		distanceFromLastObs++;
		noObstacle--;
	}
}
void updateDino() {
	dino.positon=dino.positon + dino.velocita;
	if (dino.positon<=0) {
		dino.velocita=0;
		dino.positon=0;
	}else dino.velocita-=gravity;
	bool ostacolo=testaListOstacoli->next->ostacolo;
	if(ostacolo) {
		if (dino.positon<=3) {
			gameOverLogic();
		}
	}
}
void jumpDino() {
	if (dino.positon!=0) return;
	dino.velocita=3;

}
void renderFrame(){
	for (int i=0; i<SCREENWIDTH; i++) {
		if ((distanza+i)%2==0) cout<<"*";
		else cout<<" ";
	}
	cout<<endl;
	cout<<distanza<<endl;
	updateDino();
	genOstacoli();
	for(int i=0; i<5; i++){
		if((dino.positon+1)==(7-i)) cout<<"  \\^-/\n";
		else if((dino.positon)==(7-i))   cout<<"  #\n";
		else cout<<endl;
	}
	for(int i=0; i<3; i++){
		Nodo* p=testaListOstacoli;
		string line;
		while(p){
			if(p->ostacolo){
				line+="##";
			}
			else line+="  ";
			p=p->next;
		}
		if((dino.positon+1)==(2-i)) line.replace(2,2,"^_");
		if((dino.positon)==(2-i))   line.replace(2,1,"#");
		cout<<line<<"\n";
	}
	string line;
	for (int i=0; i<SCREENWIDTH; i++) {
		if ((distanza+i)%2==0) line+='-';
		else line+=' ';
	}
	line+='\n';
	cout<<line;
}

void menu() {
	cout<<" ____  _                ____"<<endl
		<<"|  _ \\(_)_ __   ___    / ___|_ __  _ __"<<endl
		<<"| | | | | '_ \\ / _ \\  | |   | '_ \\| '_ \\"<<endl
		<<"| |_| | | | | | (_) | | |___| |_) | |_) |"<<endl
		<<"|____/|_|_| |_|\\___/   \\____| .__/| .__/"<<endl
		<<"                            |_|   |_|"<<endl
		<<""<<endl
		<<""<<endl
		<<"  PREMI ENTER PER INIZIARE..."<<endl;

	cin.ignore();
}

int main(){
	menu();
	prepareLevel();
	while(true) {
		clear_();
		renderFrame();
		if (testaListOstacoli->next->next->next->next->ostacolo) jumpDino();
		sleep_(100);
	}
}
