#ifndef ELFLIST_H_INCLUDED
#define ELFLIST_H_INCLUDED

#include <iostream>
#include <string>
#include <cstdio>
#include <filesystem>

using namespace std;

typedef unsigned int uint;

typedef struct elemenElf* adrElf;
typedef struct elemenSym* adrSym;
typedef struct elemenRel* adrRel;
typedef struct elemenGeneric* adrGrc;
typedef struct elemenDynsym* adrDynsym;

struct grcList{
    adrGrc head;
    uint size;
};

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

struct elemenElf{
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

void createElfList(elfList &L);
void createSymList(symList &L);
void createRelList(relList &L);
void createGrcList(grcList &L);

// start with Elfinfo data{} so the unused fields get zeroed
// createElfElm takes over the needed and alias lists so dont free them twice
adrElf createElfElm(const Elfinfo &data);
adrSym createSymElm(const SymInfo &data);
adrGrc createGrcListElm(const string &data);
adrDynsym createDynsmElm(const DynsymEvidence &data);

// if an elf or symbol insert gets skipped, whoever made the node still has to free it
void insertELF(elfList &L, adrElf p);
void insertSym(symList &L, adrSym p);
void insertRel(relList &L, elfList EL, symList SL,
               adrElf elf, adrSym symbol, const string &role,
               const string &origin = "Manual");
void insertGrc(grcList &L, adrGrc p);

adrElf searchElf(elfList L, const string &target);
adrElf searchElfById(elfList L, uint id);
adrSym searchSym(symList L, const string &target);
adrSym searchSymById(symList L, uint id);
adrRel searchRel(relList L, adrElf elf, adrSym symbol, const string &role = "");
adrRel searchRelById(relList L, uint id);
adrGrc searchGrc(adrGrc head, const string &target);

void deleteElf(elfList &L, relList &RL, uint id);
void deleteSym(symList &L, relList &RL, uint id);
void deleteRel(relList &L, uint id);
void editRelElf(relList &L, elfList EL, uint relationId, adrElf newElf);
void editRelSym(relList &L, symList SL, uint relationId, adrSym newSym);
void destroyElfElm(adrElf p);
void destroyLists(elfList &EL, symList &SL, relList &RL);

void showAllElf(elfList L);
void showAllSym(symList L);
void showSymbolsOfElf(relList L, adrElf elf);
void showElfsOfSymbol(relList L, adrSym symbol);
void showAllElfWithSymbols(elfList EL, relList RL);
void showAllSymWithElfs(symList SL, relList RL);
uint countSymbolsOfElf(relList L, adrElf elf);
uint countElfsOfSymbol(relList L, adrSym symbol);
uint countUnlinkedElfs(elfList EL, relList RL);
uint countUnlinkedSymbols(symList SL, relList RL);

string runReadelf(const string &flag, const string &path, int &status);
string getHeaderData(const string &field, const string &input);
void importNeedSO(const string &input, Elfinfo &data);
void importElfData(elfList &EL, symList &SL, relList &RL, const string &path);
void scanElfDirectory(elfList &EL, symList &SL, relList &RL, const string &path);
void showElfInfo(adrElf elf);
void showElfSymbols(relList L, adrElf elf, const string &role);
void showSymbolElfs(relList L, adrSym symbol, const string &role);
void showCommonImports(relList L, adrElf first, adrElf second);
void showOnlyImports(relList L, adrElf first, adrElf second);
void showLibraryUsers(elfList L, const string &library);
void showStats(elfList EL, symList SL, relList RL);

#endif
