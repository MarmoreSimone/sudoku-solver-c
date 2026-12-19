//posso non usare i puntatori in quanto alle funzioni viene passato l'indirizzo della matrice in memoria, sono possibili side effect, vedi slide 76
#include<stdio.h>
#include<stdbool.h>

typedef struct Casella{
	int valore;		//valore effettivo
	int poss[9];	//valori possibili
	} casella;

/*
static void stampaPoss(casella matrice[9][9]){
	for(int i = 0; i < 9; ++i) {
		for(int j = 0; j < 9; ++j) {	
			printf("[%d][%d] : ",i,j);
			for(int k=0; k<9; k++) {
				printf("%d ", matrice[i][j].poss[k]);
				}
				printf("\n");
		}
	}
}
*/

int somma(casella matrice[9][9]){
	//fa la somma di tutti gli elementi della matrice
int sum=0;
for(int i=0; i<9;i++){
	for(int j=0;j<9;j++){
			sum = sum + matrice[i][j].valore;
		}
	}
return(sum);
}

void aggiornaPoss(casella matrice[9][9],int value,int i,int j){
	//aggiorno i valori degli indici delle caselle tenendo conto dell'ultimo valore messo
	//azzero valori su righa e colonna
	for(int p=0;p<9;p++){
		matrice[i][p].poss[value-1] = 0;
		matrice[p][j].poss[value-1] = 0;
	}
	//azzero valori nel box
	for(int v =(i/3)*3; v<(i/3)*3+3; v++){
		for(int f =(j/3)*3; f<(j/3)*3+3; f++){
			matrice[v][f].poss[value-1] = 0;			
			}
		}
}	
	
void candidate_checking_method(casella matrice[9][9]){ 
//il metodo consiste nel vedere se c'è qualche casella con un solo possibile valore, dopo aver dato l'effettivo valore alla casella aggiorno
//i valori degli indici delle celle nella stessa riga colonna e riquadro
	for(int i=0;i<9;i++){
		for(int j=0;j<9;j++){
			if(matrice[i][j].valore == 0){
					int c=0, temp=0;
					for(int u=0;u<9;u++){
						if(matrice[i][j].poss[u] != 0){
							c++;
							temp = temp + matrice[i][j].poss[u];
						}
						
						}
					if(c==1){
						matrice[i][j].valore = temp;
						aggiornaPoss(matrice,temp,i,j);
						}
				}
			}
		}

	
}

void place_finding_method(casella matrice[9][9]){
//in ogni riga colonna e box controllo in quante posizioni possono mettere un numero, se c'e un solo posto disponibile sarà quello	

//controllo righe
//fisso riga
for(int i=0;i<9;i++){
	//fisso colonna
	for(int j=0;j<9;j++){
		//controllo se valore non e' settato
		if(matrice[i][j].valore == 0){
		//controllo gli elementini degli elementi della riga
		for(int k=0;k<9;k++){
			if(matrice[i][j].poss[k] != 0){
				int c=0,temp=0;
				temp = matrice[i][j].poss[k];
				//riscorro gli elementi della riga
				for(int y=0;y<9;y++){
					//controllo un'altro elemento della stessa riga può avere lo stesso valore
					if((matrice[i][y].poss[k] == temp) && y!=j && (matrice[i][y].valore == 0))
						c++;
					}
				if(c==0){
					matrice[i][j].valore = temp;
					aggiornaPoss(matrice,temp,i,j);
					}
				}
		
			}
		}
	}
}


//controllo colonne
//fisso colonna
for(int j=0;j<9;j++){
	//fisso riga
	for(int i=0;i<9;i++){
		//controllo se valore non e' settato
		if(matrice[i][j].valore == 0){
		//controllo gli elementini degli elementi della riga
		for(int k=0;k<9;k++){
			if(matrice[i][j].poss[k] != 0){
				int c=0,temp=0;
				temp = matrice[i][j].poss[k];
				//riscorro gli elementi della colonna
				for(int y=0;y<9;y++){
					//controllo un'altro elemento della stessa colonna può avere lo stesso valore
					if((matrice[y][j].poss[k] == temp) && y!=i && (matrice[y][j].valore == 0))
						c++;
					}
				if(c==0){
					matrice[i][j].valore = temp;
					aggiornaPoss(matrice,temp,i,j);
					}
				}
		
			}
		}
	}
}

//contollo box
for(int i=0;i<9;i++){
	for(int j=0;j<9;j++){
		if(matrice[i][j].valore == 0){
			for(int k=0;k<9;k++){
				if(matrice[i][j].poss[k] != 0){
					int c=0,temp=0;
					temp = matrice[i][j].poss[k];
					for(int v =(i/3)*3; v<(i/3)*3+3; v++){
						for(int f =(j/3)*3; f<(j/3)*3+3; f++){
							if((matrice[v][f].poss[k] == temp)  && (v!=i || f!=j) && (matrice[v][f].valore == 0)) 
									c++;			
									}
							}
						if(c==0){
					matrice[i][j].valore = temp;
					aggiornaPoss(matrice,temp,i,j);
					}
					}//fine secondo if
				
				
					
			}//fine primo ciclo k

		}//fine primo if
				
	}//fine primo ciclo j
	
}//fine primo ciclo i

}//fine funzione

void hidden_solo(casella matrice[9][9]){
//controllo nei box se i valori possibili di un numero si trovano tutti nella stessa riga o colonna, in caso affermativo elimino la possibilita'
//di inserire quel valore negli altri box, sempre nella stessa riga o colonna
	//primi 2 for scorro tutti i 9 box
	for(int i=0;i<9;i=i+3){
		for(int j=0;j<9;j=j+3){
			//altri 2 for scorro gli elementi dei singoli box
			for(int v =i; v<i+3; v++){
				for(int f =j; f<j+3; f++){
					if(matrice[v][f].valore == 0)
					{
						for(int k=0;k<9;k++){
							if(matrice[v][f].poss[k] !=0){
								int c=0;
									//riscorro gli elementi del box, prima conto quanti ce ne sono
									for(int m = i; m< i+3; m++){
										for(int n = j ;n < j+3; n++){
											if((matrice[m][n].poss[k] == matrice[v][f].poss[k]) && (matrice[m][n].valore == 0)){
												c++;
												}//fine if confronto poss
											
											}//fine for n
											
										}//fine for m
										
										if(c==2){//riscorro gli elementi questa volta applicando i cambiamenti
									for(int m = i;m<i+3;m++){
										for(int n = j; n < j+3; n++){
											if((matrice[m][n].poss[k] == matrice[v][f].poss[k]) && (matrice[m][n].valore == 0)){
												if(v==m && f!=n){
													switch(j){
														case(0):
														for(int z=3;z<9;z++){
															matrice[v][z].poss[k] = 0;
															}													
														break;													
														case(3):
														for(int z=0;z<3;z++){
															matrice[v][z].poss[k] = 0;
															}
															
														for(int z=6;z<9;z++){
															matrice[v][z].poss[k] = 0;
															}
														break;
														
														case(6):
														for(int z=0;z<6;z++){
															matrice[v][z].poss[k] = 0;
															}
														break;	
															default:
																printf("problemi");
														}//fine switch 1													
													}
												else if(v!=m && f==n){
														switch(i){
														case(0):
														for(int z=3;z<9;z++){
															matrice[z][f].poss[k] = 0;
															}													
														break;													
														case(3):
														for(int z=0;z<3;z++){
															matrice[z][f].poss[k] = 0;
															}
															
														for(int z=6;z<9;z++){
															matrice[z][f].poss[k] = 0;
															}
														break;
														
														case(6):
														for(int z=0;z<6;z++){
															matrice[z][f].poss[k] = 0;
															}
														break;	
														default:
														printf("problemi");
														}//fine switch 2

													}//fine else if
												
												
												}//fine if confronto poss
											
											}//fine for n
											
										}//fine for m
	
									}//fine if c==2
							}//fine if poss !=0
							
						}//fine for k
						
					}//fine primo if
							
					}//fine for f
					
				}//fine for v
				
			}//fine for j
			
		}//fine for i
	
	}//fine funzione

int controllo(unsigned char (*problem)[9][9],int i,int j,int value){
//funzione per controllare se un valore puo' essere messo in una cella
	//ritorna 0 se il controllo fallisce
	if(value == 0)
		return 0;
	//controllo riga e colonna
	for(int p=0;p<9;p++){
			if((*problem)[p][j] == value)
				return 0;	

			if((*problem)[i][p] == value)
				return 0;	
		}
	//controllo box
	for(int v =(i/3)*3; v<(i/3)*3+3; v++){
		for(int f =(j/3)*3; f<(j/3)*3+3; f++){
				if((*problem)[v][f] == value)
					return 0;
			}
		}
		
		return 1;
	}

bool piena(unsigned char (*problem)[9][9]){
//controllo se tutte le caselle della matrice hanno un valore
	for(int i=0;i<9;i++){
		for(int j=0;j<9;j++){
			if((*problem)[i][j] == 0)
				return false;
		}
	}
	return true;
	}

void backtracking(unsigned char (*problem)[9][9]){
	for(int i=0;i<9;i++){
		for(int j=0;j<9;j++){
			if((*problem)[i][j] == 0){
				for(int k=1;k<10;k++){
						if(controllo(problem,i,j,k)){
							(*problem)[i][j] = k;
							backtracking(problem);
							if(!piena(problem))		
								(*problem)[i][j] = 0;
							}
					}//fine for k
					return ;
				}//fine primo if
			
			}//fine for j
		
		}//fine for i
}
	
void solve(unsigned char (*problem)[9][9])
{

casella matr[9][9];		//definisco matrice con struct casella

//riempo tutti i valori di poss
for(int i=0; i<9;i++){
	for(int j=0;j<9;j++){
		for(int k=0;k<9;k++)
			matr[i][j].poss[k] = k + 1;
			}	
		}
	
//riempo la nuova matrice 
for(int i=0; i<9;i++){
	for(int j=0;j<9;j++){
		if((*problem)[i][j] != 0){
			matr[i][j].valore = (*problem)[i][j];
			aggiornaPoss(matr,(*problem)[i][j],i,j);
			}
		else{
			matr[i][j].valore = 0;
			}	
		}
	}


int c1=0,c2=0;

do{
	c1=somma(matr);	
	candidate_checking_method(matr);
	c2=somma(matr);	

	if(c1 == c2){
	place_finding_method(matr);
	c2=somma(matr);
	}
	
	if(c1==c2){
		hidden_solo(matr);
		candidate_checking_method(matr);
		place_finding_method(matr);
		c2=somma(matr);
		}
	
	}while(c1!=c2);
	


//copio matrice
for(int i=0; i<9;i++){
	for(int j=0;j<9;j++){
			(*problem)[i][j] = matr[i][j].valore;
			}	
		}


if(!piena(problem))
	backtracking(problem);

	}
	

