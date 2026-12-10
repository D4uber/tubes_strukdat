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

adrGrc createGrcListElm(string data){
  adrGrc p = new elemenGrc;
  p -> info = data;
  p -> next = nullptr;
  return p;
}

adrDynsym createDynsmElm(DynsymEvidence data){
  adrDynsym p = new elemenDynsym;
  p -> info = data;
  p -> next = nullptr;
  return p;
}

//insert list
void insertELF(elfList &L, adrElf p){
  p -> info.id = L.nextid++;
  if (L.head == nullptr){
    L.head = p;
    L.tail = p;
  }else{
    L.tail -> next = p;
    L.tail = p;
  }
  L.size++;
  L.nextid++;
}

void insertGrc(grcList &L, adrGrc p){
  if (L.head == nullptr){
    L.head = p;
  }else{
    adrGrc q = L.head;
    while (q -> next != nullptr){
      q = q -> next;
    }
    q = q -> next = p;
  }
  L.size++;
}

void insertDynsym(dynsymList &L, adrDynsym p){
  if (L.head == nullptr){
    L.head = p;
  }else{
    adrDynSym q = L.head;
    while (q -> next != nullptr){
      q = q -> next;
    }
    q -> next = p;
  }
  L.size++;
}

//searching
adrElf searchElf(elfList L, string &target){
  adrElf p = L.head;
  while (p != nullptr){
    if (p->info == target){  //ini mau dibuat bisa cari semua info yang ada di tipe data ElfInfo dalam satu func ini atau pisah2?
      return p;
    }
    p = p -> next;
  }
  return nullptr;
}

adrGrc searchGrc(adrGrc head, string &target){
  adrGrc p = head;
  while (p != nullptr){       
    if (p -> info == target){
      return p;
    }
    p = p -> next;
  }
  return nullptr;
}

adrDynsym searchDynsym(dynsymList L, string target){
  adrDynsym p = L.head;
  while (p != nullptr){
    if (p->info == target){  //yang ini juga mau dibuat cari semua info yang ada di tipe data DynsymEvidence atau gimana??
      return p;
    }
    p = p -> next;
  }
  return nullptr;
}


//delete
void deleteAfterELf(elfList &L, adrElf prec, adrElf &p){
  if              //yang ini yakin ja? cuma delete after. la nanti kalo hapus yang paling depan ama belakang gimana? tetep butuh dlt first ama last gasih?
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

string getNeedSO(const string& field, const string& input){
        int start = input.find(field); //this outputs info, erasing is in parent func
        return input.substr(input.find("[", start)+1, input.find("]", start)-input.find("]")-1);
}

void delNeedSOl(const string& field, string& input){
        input.erase(input.find(field),input.find("]",input.find(field))-input.find(field)+1);
}

void importNeedSO(string input, ElfInfo& data){
        while (input.contains("(NEEDED)")){
                insertGrc(data.needed, createGrcListElm(getNeedSO("(NEEDED)", input)));
                delNeedSOl("(NEEDED)", input);
        }
        if (input.contains("(SONAME)")){
                data.soname = getNeedSO("(SONAME)", input);
                delNeedSOl("(SONAME)", input);
        }
}




// importers
//
// main
// elflist ElfL
// createElfList
// ...
// iterator elfl
//      importelfdata elfl
//      ...other imports
// createElfList
void importElfData(elfList& L, const string& path){ //dont forget to add a check if path is good
        string header = runReadelf("-h", path);
        string dynamic = runReadelf("-d -W", path);

        ElfInfo data;
        createGrcList(data.needed);

        data.id = L.nextid;
        data.fileSize = filesystem::file_size(path);
        data.path = path;
        data.machine = getHeaderData("Machine", header);
        data.elfClass = getHeaderData("Class", header);
        data.endian = getHeaderData("Data", header);
        importNeedSO(dynamic, data);
        data.origin = "Scanned";

        insertELF(L, createElfElm(data));
}

// elf importer
// first you create the elfdata
// put that data into the elf element
// then insert that element into list
//
