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

void createRelList(relLi &L){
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

adrDynsym searchDynsym(dynsymList L, string &target){
  adrDynsym p = L.head;
  while (p != nullptr){
    if (p -> info.rawName == target){  //yang ini juga mau dibuat cari semua info yang ada di tipe data DynsymEvidence atau gimana??
      return p;
    }
    p = p -> next;
  }
  return nullptr;
}


//delete

void deleteElf(elfList &L, adrElf target){
  if (L.head != nullptr && target != nullptr){
    if (L.head == target){
      L.head = L.head->next;
      if (L.head == nullptr){
        L.tail = nullptr;
      }
      while (target->info.needed != nullptr){
        deleteGrc(target->info.needed, target->info.needed);
      }
      while (target->info.aliases != nullptr){
        deleteGrc(target->info.aliases, target->info.aliases);
      }
      delete target;
      target = nullptr;
      L.size--;
    }else{
      adrElf prec = L.head;
      while (prec->next != nullptr && prec->next != target){
        prec = prec->next;
      }
      if (prec->next != nullptr){
        if (target->next != nullptr){
          prec ->next = target->next;
        }else{
          prec->next = nullptr;
          L.tail = prec;
        }
        while (target->info.needed != nullptr){
          deleteGrc(target->info.needed, target->info.needed);
        }
        while (target->info.aliases != nullptr){
        deleteGrc(target->info.aliases, target->info.aliases);
        }
        delete target;
        target = nullptr;
        L.size--;
      }
    }
  }
}

void deleteGrc(adrGrc &head, adrGrc target){
  if (head != nullptr && target != nullptr){
    if (head == target){                        //buat hapus first bandingin kepala ama target
      head = head->next;
      delete target;
      target = nullptr;
    }else{
      adrGrc prec = head;
      while (prec->next != nullptr && prec->next != target){
        prec = prec->next;
      }
      if (prec->next != nullptr){
        if (target->next != nullptr){        //after
          prec->next = target->next;         
        }else{                               //last
          prec->next = nullptr;              
        }
        delete target;
        target = nullptr;
      }
    }
  }
}

void deleteDynsym(adrDynsym @head, adrDynsym target){
  if (head != nullptr && target != nullptr){
    if (head == target){
      head = head->next;
      delete target;
      target = nullptr;
    }else{
      adrDynsym prec = head;
      while (prec->next != nullptr && prec->next != target){
        prec = prec->next;
      }
      if (prec->next != nullptr){
        if (target->next != nullptr){
          prec->next = target->next;
        }else{
          prec->next = nullptr;
        }
        delete target;
        target = nullptr;
      }
    }
  }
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

