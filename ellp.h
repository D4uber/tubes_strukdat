#ifndef ELFLIST_H_INCLUDED
#define ELFLIST_H_INCLUDED

#include <iostream>
#include <filesystem>
#include <cstdio>

using namespace std;

typedef unsigned int uint;

typedef struct elemenElf* adrElf;
typedef struct elemenSym* adrSym;
typedef struct elemenRel* adrRel;
typedef struct elemenGeneric* adrGrc;
typedef struct elemenDynsym* adrDynsym;

struct Elfinfo{
        uint id;
        uint fileSize;
        string path;
        string machine;
        string elfClass;
        string endian;
        string soname;
        string origin;
        grcList needed;
        grcList aliases;
};

struct DynsymEvidence{
        uint symbolIdx;
        string rawName;
        string role;
        string type;
        string binding;
        string visibility;
};

struct RelInfo{
        uint id;
        string roles;
        string origin;
        adrDynsym evidence;	
};

struct SymInfo{
        uint id;
        string name;
        string origin;
};


struct elemenGeneric{
	string info;
	adrGrc next;
};

struct elemenDynsym{
	DynsymEvidence info;
	adrDynsym next;
};

struct elemenElf {
        Elfinfo info;
        adrElf next;
};

struct elemenSym{
        SymInfo info;
        adrSym next;
};

struct elemenRel{
        RelInfo info;
        adrElf elf;
        adrSym Symbol;
        adrRel next;
};

struct grcList{
	adrGrc head;
	uint size;
};

struct dynsymList{
	adrDynsym head;
	uint size;
};

struct elfList{
        adrElf head;
        adrElf tail;
        uint size;
        uint nextId;
};

struct symList{
        adrSym head;
        adrSym tail;
        uint size;
        uint nextId;
};

struct relList{
        adrRel head;
        adrRel tail;
        uint size;
        uint nextId;
};


//function definitions
//create lists
void createElfList(elfList &L);
void createSymList(symList &L);
void createRelList(relList &L);
void createGrcList(grcList &L);
void createDynsymList(dynsymList &L);

//create elements
adrElf createElfElm(ElfInfo data);
adrSym createSymElm(SymInfo data);
adr createGrcListElm(string data);
adr createDynsmElm(DynsymEvidence data);



//read the elf
//readelf -h <path>     Architecture, ELF class, endianness
//readelf -d -W <path>    SONAME and library dependencies
//readelf --dyn-syms -W <path>    Dynamic symbols, imports, exports, and evidence
//i mean i can prolly make one that can take any symbol right
string runReadelf(const string& flag, const string& path); //this should take any flag and path we throw at it
//the string output should hopefully be good
//ITS GOOD LETSGOOO

string getHeaderData(const string& field, const string& input); //for "readelf -h 'path'"
string getNeeded(string &input);
//list info data importer (auto)
void importGenericData;
void importDynsymData;
void importElfData;
void importSymbolData;
void importRelationData;



//insert last list
void insertLastElf(elfList &L, adrElf p);
void insertLastSym(apalagitu);
void insertLastRel(apalah gitu);
void insertLastGrc(grcList &L, adrGrc p);
void insertLastDynsym(dynsymList &L, adrDynsym p);

//delete
void deleteAfterElf(elfList L, adrElf prec, adrElf &p);

#endif
