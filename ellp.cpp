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

adr createGrcListElm(string data){
  adrGrc p = new elemenGrc;
  p -> info = data;
  p -> next = nullptr;
  return p;
}

adr createDynsmElm(DynsymEvidence data){
  adrDynsym p = new elemenDynsym;
  p -> info = data;
  p -> next = nullptr;
  return p;
}

//insert list
void insertLastELF(elfList &L, adrElf p){
  p -> info.id = L.nextid++;
  if (L.head == nullptr){
    L.head = p;
    L.tail = p;
  }else{
    L.tail -> next = p;
    L.tail = p;
  }
  L.size++;
}

void insertLastGrc(grcList &L, adrGrc p){
  if (L.head == nullptr){
    L.head = p;
  }else{
    adrDynsym q = L.head;
    while (q -> next != nullptr){
      q = q -> next;
    }
    q = q -> next = p;
  }
  L.size++;
}

void insertLastDynsym(dynsymList &L, adrDynsym p){
  if (L.head == nullptr){
    L.head = p;
  }else{
    adrGrc q = L.head;
    while (q -> next != nullptr){
      q = q -> next;
    }
    q -> next = p;
  }
  L.size++;
}

//searching
adrGrc searchGrc(adrGrc head, string &target){
  adrGrc p = head;
  while (p != nullptr){       //gatau bener apa engga
    if (p -> info == target){
      return p;
    }
    p = p -> next;
  }
  return nullptr;
}

adrElf searchElf(elfList L, string &target){
  adrElf p = L.head;
}

//delete
void deleteAfterELf(elfList L, ){
  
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
	int nfield = input.find(field);
	string line = input.substr(nfield, input.find('\n', nfield) - nfield);
	return line.substr(line.find_first_not_of(" \t", line.find(":")+1));
}
