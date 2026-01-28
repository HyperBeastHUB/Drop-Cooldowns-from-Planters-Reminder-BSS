#include <iostream>
#include <fstream>
#include <unordered_map>
#include <chrono>
#include <string>
using namespace std;

unordered_map<string, vector<string>> Import(int& DropCount) {
	ifstream Planters("Planters.txt");
	string PlanterNames[6] = { "Plastic","Candy","RedClay","BlueClay","Tacky","Pesticide" };
	string TempPlanter, TempDrop, TempDate, TempString;
	bool IsPlanter = 0;
	int count = 0;
	unordered_map<string, vector<string>> PlantersInfo;
	while (Planters >> TempString) {
		IsPlanter = 0;
		for (int i = 0; i < 6; i++)
			if (TempString == PlanterNames[i]) {
				IsPlanter = 1;
				TempPlanter = TempString;
			}
		if (IsPlanter == 0) {
			PlantersInfo[TempPlanter].push_back(TempString);
			DropCount++;
		}
	}
	DropCount /= 2;
	Planters.close();
	return PlantersInfo;
}

struct tm Date(unordered_map<string, vector<string>> PlantersInfo,string date) {
	string sdays(1, date[0]);
	sdays += date[1];
	int idays = stoi(sdays);
	string smonth(1, date[3]);
	smonth += date[4];
	int imonth = stoi(smonth);
	string syears(1, date[6]);
	syears += date[7];
	syears += date[8];
	syears += date[9];
	int iyears = stoi(syears);
	struct tm newtime = {};
	newtime.tm_mday = idays+30;
	newtime.tm_mon = imonth-1;
	newtime.tm_year = iyears-1900;
	mktime(&newtime);
	return newtime;
}

void WriteToFile(unordered_map<string, vector<string>> PlantersInfo) {
	ofstream Planters("PlantersUpdated.txt");
	string PlanterNames[6] = { "Plastic","Candy","RedClay","BlueClay","Tacky","Pesticide" },date;
	struct tm newtime;
	for (int i = 0; i < 6; i++) {
		Planters<<PlanterNames[i] <<":"<<endl;
		for (int k = 0; k < PlantersInfo[PlanterNames[i]].size(); k++) {
				if(k%2==0)
					Planters << "\t"<<PlantersInfo[PlanterNames[i]][k] << " - End of Cooldown: ";
				else {
					date = PlantersInfo[PlanterNames[i]][k];
					newtime = Date(PlantersInfo, date);
					Planters << newtime.tm_mday << "." << 1 + newtime.tm_mon << "." << 1900 + newtime.tm_year << endl;
				}
		}
		if (PlantersInfo[PlanterNames[i]].size()==0)
			Planters<<"\tNo current drop cooldowns on this planter.";
		Planters << endl;
	}
	Planters.close();
}


int main() {
	int DropCount = 0;
	unordered_map<string, vector<string>> PlanterDetails = Import(DropCount);
	WriteToFile(PlanterDetails);
	return 0;
}