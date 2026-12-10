#include "ellp.h"

int main(int argc, char *argv[]){
    if (argc != 2 && argc != 3){
        return 1;
    }

    elfList EL;
    symList SL;
    relList RL;
    createElfList(EL);
    createSymList(SL);
    createRelList(RL);

    string path = argv[1];
    error_code error;
    if (filesystem::is_directory(path, error)){
        scanElfDirectory(EL, SL, RL, path);
    }else{
        importElfData(EL, SL, RL, path);
    }
    if (EL.size == 0){
        destroyLists(EL, SL, RL);
        return 1;
    }

    showStats(EL, SL, RL);
    if (EL.size == 1){
        cout << '\n';
        showElfInfo(EL.head);
    }

    int status = 0;
    if (argc == 3){
        string name = argv[2];
        name = name.substr(0, name.find('@'));
        adrSym symbol = searchSym(SL, name);
        if (symbol == nullptr){
            status = 1;
        }else{
            cout << "\nImporters of " << name << '\n';
            showSymbolElfs(RL, symbol, "IMPORT");
            cout << "\nCandidate exporters of " << name << '\n';
            showSymbolElfs(RL, symbol, "EXPORT");
        }
    }

    destroyLists(EL, SL, RL);
    return status;
}
