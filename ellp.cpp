#include "ellp.h"

//create list

void createElfList(elfList &L){
	L.head = nullptr;
	L.tail = nullptr;
	L.size = 0;
	L.nextid = 1;
}

void createSymList(symList &L){
	L.head = nullptr;
	L.tail = nullptr;
	L.size = 0;
	L.nextid = 1;
}

void createRelList(relList &L){
	L.head = nullptr;
	L.tail = nullptr;
	L.size = 0;
	L.nextid = 1;
}

void createGrcList(grcList &L){
	L.head = nullptr;
	L.size = 0;
}

void createDynsymList(dynsymList &L){
	L.head = nullptr;
	L.size = 0;
}

//create element

adrElf createElfElm(ElfInfo data){
	adrElf p = new elemenElf;
	p->info = data;
	p->next = nullptr;
	return p;
}

adrSym createSymElm(SymInfo data){
	adrSym p = new elemenSym;
	p->info = data;
	p->next = nullptr;
	return p;
}










//reading elf
string runReadelf(const string& flag, const string& path){ 
	string command = "readelf " + flag + " " + path; //susceptable from injection but eh
	FILE* pipe = popen(command.c_str(), "r");
	if(pipe == nullptr){
		return "readError";
	}
	char buffer[512]; //probably enough...
	string output;
	while (fgets(buffer, sizeof buffer, pipe) != nullptr){
		output += buffer;
	}
	pclose(pipe);
	return output;
}

string getHeaderData(const string& field, const string& input){
	npos nfield = input.find(field);
	string line = input.substr(nfield, input.find('\n', nfield) - nfield);
	return line.substr(line.find_first_not_of(" \t", line.find(":")+1));
}