#include "tay_nguyen_campaign.h"

////////////////////////////////////////////////////////////////////////
/// STUDENT'S ANSWER BEGINS HERE
/// Complete the following functions
/// DO NOT modify any parameters in the functions.
////////////////////////////////////////////////////////////////////////

const int MAX_LINES = 5;         
const int MAX_LINE_LENGTH = 100;

// Task 0: Read input file
bool readFile(
    const string &filename,
    int LF1[], int LF2[],
    int &EXP1, int &EXP2,
    int &T1, int &T2, int &E)
{
  char data[MAX_LINES][MAX_LINE_LENGTH];
  int numLines = 0;

  ifstream ifs(filename);
  if (!ifs.is_open())
  {
    return false;
  }

  while (numLines < MAX_LINES && ifs.getline(data[numLines], MAX_LINE_LENGTH))
  {
    numLines++;
  }
  ifs.close();

  if (numLines < MAX_LINES)
  {
    return false;
  }

  // TODO: Extract values from the `data` array and store them in respective variables

  return true;
}
  
int ceilA(double giatri){
    int giatrithuc = round(giatri);  
    double saiso = giatri - giatrithuc;
    if (fabs(saiso) < 1e-7)   return giatrithuc;
    return ceil(giatri);  
}
// Task 1
int gatherForces(int LF1[], int LF2[])
{
  const int trongso[] = {1,2,3,4,5,7,8,9,10,12,15,18,20,30,40,50,70};
  int TongLF1=0,TongLF2=0;
  for(int i=0;i<17;i++){
    if (LF1[i]>1000) LF1[i]=1000;
    if (LF1[i]<0) LF1[i]=0; 
    if (LF2[i]>1000) LF2[i]=1000;
    if (LF2[i]<0) LF2[i]=0; 
    TongLF1=TongLF1+LF1[i]*trongso[i];
    TongLF2=TongLF2+LF2[i]*trongso[i];
  }
  return TongLF1+TongLF2; 
}

// Task 2
string determineRightTarget(const string &target)
{
	int sotrongchuoi[25],dem=0,id;
    for (int i=0;i<target.length();i++){
		if (isdigit(target[i])){
			sotrongchuoi[dem]=target[i]-'0';
			dem+=1;
		}
	}
	if ( (dem>3) || (dem==0)) return "INVALID";
	for (int i=0;i<target.length();i++){
			if ((sotrongchuoi[i]<0) || (sotrongchuoi[i]>100) ) return "INVALID"; 
		}
	if (dem==1 && sotrongchuoi[0]>=3 && sotrongchuoi[0]<=7) id=sotrongchuoi[0];
	if (dem==1 && sotrongchuoi[0]<=2 && sotrongchuoi[0]>=0) return "DECOY";
	if (dem==2){
		id=(((sotrongchuoi[0]+sotrongchuoi[1]))%5)+3;
	}
	if (dem==3){
		int max=sotrongchuoi[0];
		if (sotrongchuoi[1]>max) max=sotrongchuoi[1];
	    if (sotrongchuoi[2]>max) max=sotrongchuoi[2];
        id=(max%5)+3;
	}
	const string muctieuchinh[] = {"Buon Ma Thuot","Duc Lap","Dak Lak","National Route 21","National Route 14"};
	if ((id>=3) && (id<=7)) return muctieuchinh[id-3];
	else return "DECOY";
}

string decodeTarget(const string &message, int EXP1, int EXP2) {
if (EXP1>600) EXP1=600;
	if (EXP1<0) EXP1=0;
	if (EXP2>600) EXP2=600;
	if (EXP2<0) EXP2=0;
	int shift=(EXP1+EXP2)%26;
	string messageM;
	string messageS;
	if ((EXP1>=300) && (EXP2>=300)){
		for (int i=0;i<message.length();i++){
			if((message[i]>= 'a') && (message[i]<='z')){
                messageM[i]=(message[i]-'a'+shift)%26+'a';
            }
            else if((message[i]>= 'A') && (message[i]<='Z')){
                messageM[i]=(message[i]-'A'+shift)%26+'A';
            }
            else if (!isdigit(message[i]) && message[i] != ' ' )  return "INVALID";
		}
	}
	if ((EXP1<300) && (EXP2<300)){
		for (int i=message.length();i>=0;i--){
		messageM+=message[i];
	}
	    const string c1[] ={"BUON MA THUOT","DUC LAP","DAK LAK","NATIONAL ROUTE 21","NATIONAL ROUTE 14"};
		const string c2[] ={"Buon Ma Thuot","Duc Lap","Dak Lak","National Route 21","National Route 14"};
		for (int i=0;i<message.length();i++){
			messageS[i]+=toupper(messageM[i]);
		}
		for (int i=0;i<message.length();i++){
		    if (messageS==c1[i]) return c2[i];
		}
		
	}
}

// Task 3
void manageLogistics(int LF1, int LF2, int EXP1, int EXP2, int &T1, int &T2, int E)
{
	if (EXP1>600) EXP1=600;
	if (EXP1<0) EXP1=0;
	if (EXP2>600) EXP2=600;
	if (EXP2<0) EXP2=0;
    if (T1>3000) T1=3000;
	if (T1<0) T1=0;
	if (T2>3000) T2=3000;
	if (T2<0) T2=0;
	int ceilA(double giatri) {
    int giatrithuc = round(giatri);  
    double saiso = giatri - giatrithuc;
    if (fabs(saiso) < 1e-7)   return giatrithuc;
    return ceil(giatri);  
}
	double deltaT;
	if (LF1 + LF2 == 0){
		deltaT=0;
	}
	deltaT=((LF1/float(LF1+LF2))*(T1+T2))*(1+(EXP1-EXP2)*1.0/100);
    if (E==0){
    	T1+=ceilA(deltaT);
	    T2+=(T1+T2)-ceil(deltaT);
	}
	else if (E>=1 && E<=9){
		T1=ceilA(T1-(E*0.01)*T1);
		T2=ceilA(T2-(E*0.005)*T2);
	}
	else if (E>=10 && E<=29){
		T1=ceilA(T1+E*50);
		T2=ceilA(T1+E*50);
	}
	else if (E>=30 && E<=59){
		T1=ceilA(T1+(E*0.005)*T1);
		T2=ceilA(T2+(E*0.002)*T2);
	}
	
}

// Task 4
int planAttack(int LF1, int LF2, int EXP1, int EXP2, int T1, int T2, int battleField[10][10])
{
    if (EXP1>600) EXP1=600;
	if (EXP1<0) EXP1=0;
	if (EXP2>600) EXP2=600;
	if (EXP2<0) EXP2=0;
    if (T1>3000) T1=3000;
	if (T1<0) T1=0;
	if (T2>3000) T2=3000;
	if (T2<0) T2=0;
	int ceilA(double giatri) {
    int giatrithuc = round(giatri);  
    double saiso = giatri - giatrithuc;
    if (fabs(saiso) < 1e-7)   return giatrithuc;
    return ceil(giatri);  
}
	double S=(LF1+LF2)+(EXP1+EXP2)*5+(T1+T2)*2;
	for (int i=0,i<9,i++){
		for (int j=0,j<9,j++){
			if (i%2==1) S=S-((battleField[i][j])*3.0)/2;
			else S=S-((battleField[i][j])*2.0)/3;
		}
	}
	if (S != floor(S)) {
    S = ceilA(S);
}
	return S;
}

// Task 5
int resupply(int shortfall, int supply[5][5])
{
	int TongTiepTe[25], sothutu=0, TG=3000;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            TongTiepTe[sothutu] = supply[i][j];
            sothutu+=1;
        }
    }
    for (int x = 0; x < 21; x++) {
        for (int y = x + 1; y < 22; y++) {
            for (int z = y + 1; z < 23; z++) {
                for (int t = z + 1; t < 24; t++) {
                    for (int w = t + 1; w < 25; w++) {
                        int TongAll=TongTiepTe[x]+TongTiepTe[y]+TongTiepTe[z]+TongTiepTe[t]+TongTiepTe[w];
                        if (TongAll >= shortfall && TongAll <= TG) {
                            TG = TongAll;
                        }
                    }
                }
            }
        }
    }
  return 0;
}

////////////////////////////////////////////////
/// END OF STUDENT'S ANSWER
////////////////////////////////////////////////
