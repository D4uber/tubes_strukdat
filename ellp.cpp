#include "ellp.h"

void createElfList(elfList &L){
    L.head = nullptr;
    L.tail = nullptr;
    L.size = 0;
    L.nextId = 1;
}

void createSymList(symList &L){
    L.head = nullptr;
    L.tail = nullptr;
    L.size = 0;
    L.nextId = 1;
}

void createRelList(relList &L){
    L.head = nullptr;
    L.tail = nullptr;
    L.size = 0;
    L.nextId = 1;
}

void createGrcList(grcList &L){
    L.head = nullptr;
    L.size = 0;
}

adrElf createElfElm(const Elfinfo &data){
    adrElf p = new elemenElf;
    p->info = data;
    p->next = nullptr;
    return p;
}

adrSym createSymElm(const SymInfo &data){
    adrSym p = new elemenSym;
    p->info = data;
    p->next = nullptr;
    return p;
}

adrGrc createGrcListElm(const string &data){
    adrGrc p = new elemenGeneric;
    p->info = data;
    p->next = nullptr;
    return p;
}

adrDynsym createDynsmElm(const DynsymEvidence &data){
    adrDynsym p = new elemenDynsym;
    p->info = data;
    p->next = nullptr;
    return p;
}

adrElf searchElf(elfList L, const string &target){
    adrElf p = L.head;
    while (p != nullptr){
        if (p->info.path == target){
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

adrElf searchElfById(elfList L, uint id){
    adrElf p = L.head;
    while (p != nullptr && p->info.id != id){
        p = p->next;
    }
    return p;
}

adrSym searchSym(symList L, const string &target){
    adrSym p = L.head;
    while (p != nullptr && p->info.name != target){
        p = p->next;
    }
    return p;
}

adrSym searchSymById(symList L, uint id){
    adrSym p = L.head;
    while (p != nullptr && p->info.id != id){
        p = p->next;
    }
    return p;
}

adrRel searchRel(relList L, adrElf elf, adrSym symbol, const string &role){
    adrRel p = L.head;
    while (p != nullptr){
        if (p->elf == elf && p->Symbol == symbol && (role.empty() || p->info.roles == role)){
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

adrRel searchRelById(relList L, uint id){
    adrRel p = L.head;
    while (p != nullptr && p->info.id != id){
        p = p->next;
    }
    return p;
}

adrGrc searchGrc(adrGrc head, const string &target){
    adrGrc p = head;
    while (p != nullptr && p->info != target){
        p = p->next;
    }
    return p;
}

adrElf findElfNode(elfList L, adrElf elf){
    adrElf p = L.head;
    while (p != nullptr && p != elf){
        p = p->next;
    }
    return p;
}

adrSym findSymNode(symList L, adrSym symbol){
    adrSym p = L.head;
    while (p != nullptr && p != symbol){
        p = p->next;
    }
    return p;
}

void insertELF(elfList &L, adrElf p){
    if (p == nullptr || p->info.path.empty() || searchElf(L, p->info.path) != nullptr){
        return;
    }

    p->info.id = L.nextId++;
    p->next = nullptr;
    if (L.head == nullptr){
        L.head = p;
    }else{
        L.tail->next = p;
    }
    L.tail = p;
    L.size++;
}

void insertSym(symList &L, adrSym p){
    if (p == nullptr || p->info.name.empty() || searchSym(L, p->info.name) != nullptr){
        return;
    }

    p->info.id = L.nextId++;
    p->next = nullptr;
    if (L.head == nullptr){
        L.head = p;
    }else{
        L.tail->next = p;
    }
    L.tail = p;
    L.size++;
}

void insertRel(relList &L, elfList EL, symList SL,
               adrElf elf, adrSym symbol, const string &role, const string &origin){
    if (role != "IMPORT" && role != "EXPORT"){
        return;
    }
    if (findElfNode(EL, elf) == nullptr || findSymNode(SL, symbol) == nullptr){
        return;
    }
    // same elf and symbol can still have both roles, just no repeats of the same role
    if (searchRel(L, elf, symbol, role) != nullptr){
        return;
    }

    adrRel p = new elemenRel;
    p->info.id = L.nextId++;
    p->info.roles = role;
    p->info.origin = origin;
    p->info.evidence = nullptr;
    p->elf = elf;
    p->Symbol = symbol;
    p->next = nullptr;

    if (L.head == nullptr){
        L.head = p;
    }else{
        L.tail->next = p;
    }
    L.tail = p;
    L.size++;
}

void insertGrc(grcList &L, adrGrc p){
    if (L.head == nullptr){
        L.head = p;
    }else{
        adrGrc q = L.head;
        while (q->next != nullptr){
            q = q->next;
        }
        q->next = p;
    }
    L.size++;
}

void destroyGrc(grcList &L){
    while (L.head != nullptr){
        adrGrc p = L.head;
        L.head = p->next;
        delete p;
    }
    L.size = 0;
}

void destroyEvidence(adrDynsym &head){
    while (head != nullptr){
        adrDynsym p = head;
        head = p->next;
        delete p;
    }
}

void destroyElfElm(adrElf p){
    destroyGrc(p->info.needed);
    destroyGrc(p->info.aliases);
    delete p;
}

void deleteRelNode(relList &L, adrRel prev, adrRel p){
    if (prev == nullptr){
        L.head = p->next;
    }else{
        prev->next = p->next;
    }
    if (L.tail == p){
        L.tail = prev;
    }
    L.size--;
    destroyEvidence(p->info.evidence);
    delete p;
}

void deleteRel(relList &L, uint id){
    adrRel prev = nullptr;
    adrRel p = L.head;
    while (p != nullptr && p->info.id != id){
        prev = p;
        p = p->next;
    }
    if (p == nullptr){
        return;
    }
    deleteRelNode(L, prev, p);
}

// pass the node we're deleting and leave the other side nullptr
void deleteEndpointRelations(relList &L, adrElf elf, adrSym symbol){
    adrRel prev = nullptr;
    adrRel p = L.head;
    while (p != nullptr){
        // save next first because we might delete p here
        adrRel next = p->next;
        if (p->elf == elf || p->Symbol == symbol){
            deleteRelNode(L, prev, p);
        }else{
            prev = p;
        }
        p = next;
    }
}

void deleteElf(elfList &L, relList &RL, uint id){
    adrElf prev = nullptr;
    adrElf p = L.head;
    while (p != nullptr && p->info.id != id){
        prev = p;
        p = p->next;
    }
    if (p == nullptr){
        return;
    }

    // get rid of any links to this elf before freeing it
    deleteEndpointRelations(RL, p, nullptr);
    if (prev == nullptr){
        L.head = p->next;
    }else{
        prev->next = p->next;
    }
    if (L.tail == p){
        L.tail = prev;
    }
    L.size--;
    destroyElfElm(p);
}

void deleteSym(symList &L, relList &RL, uint id){
    adrSym prev = nullptr;
    adrSym p = L.head;
    while (p != nullptr && p->info.id != id){
        prev = p;
        p = p->next;
    }
    if (p == nullptr){
        return;
    }

    // a symbol can be shared so there might be more than one link to clean up
    deleteEndpointRelations(RL, nullptr, p);
    if (prev == nullptr){
        L.head = p->next;
    }else{
        prev->next = p->next;
    }
    if (L.tail == p){
        L.tail = prev;
    }
    L.size--;
    delete p;
}

void editRelElf(relList &L, elfList EL, uint relationId, adrElf newElf){
    adrRel p = searchRelById(L, relationId);
    if (p == nullptr || findElfNode(EL, newElf) == nullptr){
        return;
    }
    if (p->elf == newElf){
        return;
    }
    if (searchRel(L, newElf, p->Symbol, p->info.roles) != nullptr){
        return;
    }

    // the old readelf row was for the old elf so it doesnt belong on this link anymore
    p->elf = newElf;
    p->info.origin = "Manual";
    destroyEvidence(p->info.evidence);
}

void editRelSym(relList &L, symList SL, uint relationId, adrSym newSym){
    adrRel p = searchRelById(L, relationId);
    if (p == nullptr || findSymNode(SL, newSym) == nullptr){
        return;
    }
    if (p->Symbol == newSym){
        return;
    }
    if (searchRel(L, p->elf, newSym, p->info.roles) != nullptr){
        return;
    }

    // same thing here, the scanned row was for a different symbol
    p->Symbol = newSym;
    p->info.origin = "Manual";
    destroyEvidence(p->info.evidence);
}

void destroyLists(elfList &EL, symList &SL, relList &RL){
    while (RL.head != nullptr){
        deleteRelNode(RL, nullptr, RL.head);
    }
    while (EL.head != nullptr){
        deleteElf(EL, RL, EL.head->info.id);
    }
    while (SL.head != nullptr){
        deleteSym(SL, RL, SL.head->info.id);
    }
}

void showAllElf(elfList L){
    adrElf p = L.head;
    while (p != nullptr){
        cout << p->info.id << "  " << p->info.path << " [" << p->info.origin << "]\n";
        p = p->next;
    }
}

void showAllSym(symList L){
    adrSym p = L.head;
    while (p != nullptr){
        cout << p->info.id << "  " << p->info.name << " [" << p->info.origin << "]\n";
        p = p->next;
    }
}

void showRelInfo(adrRel p){
    cout << " (relation " << p->info.id << ", " << p->info.roles
        << ", " << p->info.origin << ")\n";
    adrDynsym q = p->info.evidence;
    while (q != nullptr){
        cout << "    #" << q->info.symbolIdx << ' ' << q->info.rawName << ' '
            << q->info.type << ' ' << q->info.binding << ' ' << q->info.visibility << '\n';
        q = q->next;
    }
}

// show the first link we find or the same symbol shows up twice when it has both roles
void showSymbolsOfElf(relList L, adrElf elf){
    adrRel p = L.head;
    while (p != nullptr){
        if (p->elf == elf && searchRel(L, elf, p->Symbol) == p){
            cout << p->Symbol->info.name << '\n';
        }
        p = p->next;
    }
}

void showElfsOfSymbol(relList L, adrSym symbol){
    adrRel p = L.head;
    while (p != nullptr){
        if (p->Symbol == symbol && searchRel(L, p->elf, symbol) == p){
            cout << p->elf->info.path << '\n';
        }
        p = p->next;
    }
}

void showAllElfWithSymbols(elfList EL, relList RL){
    adrElf p = EL.head;
    while (p != nullptr){
        cout << p->info.path << '\n';
        bool linked = false;
        adrRel q = RL.head;
        while (q != nullptr){
            if (q->elf == p){
                cout << "  " << q->Symbol->info.name;
                showRelInfo(q);
                linked = true;
            }
            q = q->next;
        }
        if (!linked){
            cout << "  (no symbols)\n";
        }
        p = p->next;
    }
}

void showAllSymWithElfs(symList SL, relList RL){
    adrSym p = SL.head;
    while (p != nullptr){
        cout << p->info.name << '\n';
        bool linked = false;
        adrRel q = RL.head;
        while (q != nullptr){
            if (q->Symbol == p){
                cout << "  " << q->elf->info.path;
                showRelInfo(q);
                linked = true;
            }
            q = q->next;
        }
        if (!linked){
            cout << "  (no ELFs)\n";
        }
        p = p->next;
    }
}

uint countSymbolsOfElf(relList L, adrElf elf){
    uint count = 0;
    adrRel p = L.head;
    while (p != nullptr){
        if (p->elf == elf && searchRel(L, elf, p->Symbol) == p){
            count++;
        }
        p = p->next;
    }
    return count;
}

uint countElfsOfSymbol(relList L, adrSym symbol){
    uint count = 0;
    adrRel p = L.head;
    while (p != nullptr){
        if (p->Symbol == symbol && searchRel(L, p->elf, symbol) == p){
            count++;
        }
        p = p->next;
    }
    return count;
}

uint countUnlinkedElfs(elfList EL, relList RL){
    uint count = 0;
    adrElf p = EL.head;
    while (p != nullptr){
        adrRel q = RL.head;
        while (q != nullptr && q->elf != p){
            q = q->next;
        }
        if (q == nullptr){
            count++;
        }
        p = p->next;
    }
    return count;
}

uint countUnlinkedSymbols(symList SL, relList RL){
    uint count = 0;
    adrSym p = SL.head;
    while (p != nullptr){
        adrRel q = RL.head;
        while (q != nullptr && q->Symbol != p){
            q = q->next;
        }
        if (q == nullptr){
            count++;
        }
        p = p->next;
    }
    return count;
}

// spaces in the path are fine inside quotes but a quote in the name needs its own escape
string quotePath(const string &path){
    string quoted = "'";
    size_t i = 0;
    while (i < path.size()){
        if (path[i] == '\''){
            quoted += "'\\''";
        }else{
            quoted += path[i];
        }
        i++;
    }
    quoted += "'";
    return quoted;
}

string runReadelf(const string &flag, const string &path, int &status){
    status = -1;
    if (flag != "-h" && flag != "-d -W" && flag != "--dyn-syms -W"){
        return "";
    }

    error_code error;
    string file = filesystem::absolute(path, error).string();
    if (error){
        return "";
    }
    // keep the labels in english since we look for them by name later
    string command = "LC_ALL=C readelf " + flag + " -- " + quotePath(file) + " 2>/dev/null";
    FILE *pipe = popen(command.c_str(), "r");
    if (pipe == nullptr){
        return "";
    }

    string output;
    char buffer[512];
    while (fgets(buffer, sizeof buffer, pipe) != nullptr){
        output += buffer;
    }
    bool readError = ferror(pipe);
    status = pclose(pipe);
    if (readError){
        status = -1;
    }
    if (status != 0){
        return "";
    }
    return output;
}

string trim(const string &text){
    size_t start = text.find_first_not_of(" \t\r");
    if (start == string::npos){
        return "";
    }
    size_t end = text.find_last_not_of(" \t\r");
    return text.substr(start, end - start + 1);
}

string nextLine(const string &input, size_t &start){
    size_t end = input.find('\n', start);
    if (end == string::npos){
        end = input.size();
    }
    string line = input.substr(start, end - start);
    start = end;
    if (start < input.size()){
        start++;
    }
    return line;
}

string nextWord(const string &line, size_t &start){
    start = line.find_first_not_of(" \t\r", start);
    if (start == string::npos){
        start = line.size();
        return "";
    }
    size_t end = line.find_first_of(" \t\r", start);
    if (end == string::npos){
        end = line.size();
    }
    string word = line.substr(start, end - start);
    start = end;
    return word;
}

string getHeaderData(const string &field, const string &input){
    size_t start = 0;
    while (start < input.size()){
        string line = nextLine(input, start);
        size_t colon = line.find(':');
        if (colon != string::npos && trim(line.substr(0, colon)) == field){
            return trim(line.substr(colon + 1));
        }
    }
    return "";
}

void importNeedSO(const string &input, Elfinfo &data){
    size_t lineStart = 0;
    while (lineStart < input.size()){
        string line = nextLine(input, lineStart);
        size_t column = 0;
        nextWord(line, column); // first word is the address, the tag is the one we want
        string tag = nextWord(line, column);
        if (tag != "(NEEDED)" && tag != "(SONAME)"){
            continue;
        }
        size_t start = line.find('[');
        size_t end = line.rfind(']');
        if (start == string::npos || end == string::npos || end <= start + 1){
            continue;
        }
        string name = line.substr(start + 1, end - start - 1);
        if (tag == "(SONAME)"){
            data.soname = name;
        }else if (searchGrc(data.needed.head, name) == nullptr){
            insertGrc(data.needed, createGrcListElm(name));
        }
    }
}

void addEvidence(adrRel relation, const DynsymEvidence &data){
    adrDynsym p = createDynsmElm(data);
    if (relation->info.evidence == nullptr){
        relation->info.evidence = p;
    }else{
        adrDynsym q = relation->info.evidence;
        while (q->next != nullptr){
            q = q->next;
        }
        q->next = p;
    }
}

void importDynsymData(const string &input, elfList EL, symList &SL,
                      relList &RL, adrElf elf){
    size_t lineStart = 0;
    while (lineStart < input.size()){
        string line = nextLine(input, lineStart);
        size_t column = 0;
        string number = nextWord(line, column);
        if (number.size() < 2 || number.back() != ':'){
            continue;
        }

        DynsymEvidence data{};
        size_t i = 0;
        while (i < number.size() - 1){
            char digit = number[i];
            if (digit < '0' || digit > '9'){
                break;
            }
            unsigned long long index = data.symbolIdx * 10ULL + (digit - '0');
            data.symbolIdx = index;
            if (data.symbolIdx != index){
                break;
            }
            i++;
        }
        if (i != number.size() - 1){
            continue;
        }
        // readelf puts value and size here but we dont store either one
        nextWord(line, column);
        nextWord(line, column);
        data.type = nextWord(line, column);
        data.binding = nextWord(line, column);
        data.visibility = nextWord(line, column);
        string section = nextWord(line, column);
        data.rawName = nextWord(line, column);
        if (data.rawName.empty()){
            continue;
        }
        if (data.type == "SECTION" || data.type == "FILE"){
            continue;
        }
        if (data.binding != "GLOBAL" && data.binding != "WEAK" &&
            data.binding != "UNIQUE" && data.binding != "GNU_UNIQUE"){
            continue;
        }
        if (section == "UND"){
            data.role = "IMPORT";
        }else if (data.visibility == "DEFAULT" || data.visibility == "PROTECTED"){
            data.role = "EXPORT";
        }else{
            continue;
        }

        // keep the version on the evidence but use just the name for lookups
        string name = data.rawName.substr(0, data.rawName.find('@'));
        if (name.empty()){
            continue;
        }

        adrSym symbol = searchSym(SL, name);
        if (symbol == nullptr){
            SymInfo info{};
            info.name = name;
            info.origin = "Scanned";
            symbol = createSymElm(info);
            insertSym(SL, symbol);
        }
        adrRel relation = searchRel(RL, elf, symbol, data.role);
        if (relation == nullptr){
            insertRel(RL, EL, SL, elf, symbol, data.role, "Scanned");
            relation = searchRel(RL, elf, symbol, data.role);
        }
        if (relation != nullptr){
            addEvidence(relation, data);
        }
    }
}

void importElfData(elfList &EL, symList &SL, relList &RL, const string &path){
    error_code error;
    if (!filesystem::is_regular_file(path, error)){
        return;
    }
    FILE *input = fopen(path.c_str(), "rb");
    if (input == nullptr){
        return;
    }
    // check the first four bytes so we only bring in readelf for files that look like elfs
    char magic[4];
    size_t bytesRead = fread(magic, 1, sizeof magic, input);
    fclose(input);
    if (bytesRead != sizeof magic || string(magic, sizeof magic) != "\x7f" "ELF"){
        return;
    }
    string file = filesystem::canonical(path, error).string();
    if (error || searchElf(EL, file) != nullptr){
        return;
    }

    Elfinfo data{};
    createGrcList(data.needed);
    createGrcList(data.aliases);
    unsigned long long bytes = filesystem::file_size(file, error);
    data.fileSize = bytes;
    if (error || data.fileSize != bytes){
        return;
    }
    data.path = file;
    data.origin = "Scanned";

    int status;
    string header = runReadelf("-h", file, status);
    if (status != 0){
        return;
    }
    data.machine = getHeaderData("Machine", header);
    data.elfClass = getHeaderData("Class", header);
    data.endian = getHeaderData("Data", header);
    if (data.machine.empty() || data.elfClass.empty() || data.endian.empty()){
        return;
    }
    string dynamic = runReadelf("-d -W", file, status);
    if (status != 0){
        return;
    }
    string symbols = runReadelf("--dyn-syms -W", file, status);
    if (status != 0){
        return;
    }

    adrElf p = createElfElm(data);
    importNeedSO(dynamic, p->info);
    insertELF(EL, p);
    importDynsymData(symbols, EL, SL, RL, p);
}

void scanElfDirectory(elfList &EL, symList &SL, relList &RL, const string &path){
    error_code error;
    filesystem::path root = filesystem::canonical(path, error);
    if (error){
        return;
    }
    filesystem::directory_options options = filesystem::directory_options::skip_permission_denied;
    filesystem::recursive_directory_iterator end;
    filesystem::recursive_directory_iterator p(root, options, error);
    while (!error && p != end){
        error_code entryError;
        if (!p->is_symlink(entryError) && !entryError && p->is_regular_file(entryError)){
            importElfData(EL, SL, RL, p->path().string());
        }
        p.increment(error);
    }

    // go back for aliases now that the real files have all been added
    error.clear();
    p = filesystem::recursive_directory_iterator(root, options, error);
    while (!error && p != end){
        error_code entryError;
        if (p->is_symlink(entryError)){
            filesystem::path target = filesystem::canonical(p->path(), entryError);
            filesystem::path relative = target.lexically_relative(root);
            if (!entryError && !relative.empty() && *relative.begin() != ".."){
                adrElf q = searchElf(EL, target.string());
                string alias = p->path().string();
                if (q != nullptr && searchGrc(q->info.aliases.head, alias) == nullptr){
                    insertGrc(q->info.aliases, createGrcListElm(alias));
                }
            }
        }
        p.increment(error);
    }
}

void showElfInfo(adrElf elf){
    if (elf == nullptr){
        return;
    }
    cout << elf->info.path << " [" << elf->info.origin << "]\n"
        << "  File size: " << elf->info.fileSize << " bytes\n"
        << "  Machine: " << elf->info.machine << '\n'
        << "  Class: " << elf->info.elfClass << '\n'
        << "  Data: " << elf->info.endian << '\n';
    if (!elf->info.soname.empty()){
        cout << "  SONAME: " << elf->info.soname << '\n';
    }
    cout << "  NEEDED (" << elf->info.needed.size << "):\n";
    adrGrc p = elf->info.needed.head;
    while (p != nullptr){
        cout << "    " << p->info << '\n';
        p = p->next;
    }
    p = elf->info.aliases.head;
    while (p != nullptr){
        cout << "  Alias: " << p->info << '\n';
        p = p->next;
    }
}

// only show what we actually read from the files here, manual edits are for the list
void showElfSymbols(relList L, adrElf elf, const string &role){
    adrRel p = L.head;
    while (p != nullptr){
        if (p->elf == elf && p->info.roles == role && p->info.origin == "Scanned"){
            cout << p->Symbol->info.name << '\n';
        }
        p = p->next;
    }
}

void showSymbolElfs(relList L, adrSym symbol, const string &role){
    adrRel p = L.head;
    while (p != nullptr){
        if (p->Symbol == symbol && p->info.roles == role && p->info.origin == "Scanned"){
            cout << p->elf->info.path << '\n';
        }
        p = p->next;
    }
}

void showCommonImports(relList L, adrElf first, adrElf second){
    if (first == nullptr || second == nullptr){
        return;
    }
    adrRel p = L.head;
    while (p != nullptr){
        if (p->elf == first && p->info.roles == "IMPORT" && p->info.origin == "Scanned"){
            adrRel q = searchRel(L, second, p->Symbol, "IMPORT");
            if (q != nullptr && q->info.origin == "Scanned"){
                cout << p->Symbol->info.name << '\n';
            }
        }
        p = p->next;
    }
}

void showOnlyImports(relList L, adrElf first, adrElf second){
    if (first == nullptr || second == nullptr){
        return;
    }
    adrRel p = L.head;
    while (p != nullptr){
        if (p->elf == first && p->info.roles == "IMPORT" && p->info.origin == "Scanned"){
            adrRel q = searchRel(L, second, p->Symbol, "IMPORT");
            if (q == nullptr || q->info.origin != "Scanned"){
                cout << p->Symbol->info.name << '\n';
            }
        }
        p = p->next;
    }
}

void showLibraryUsers(elfList L, const string &library){
    adrElf p = L.head;
    while (p != nullptr){
        if (p->info.origin == "Scanned" && searchGrc(p->info.needed.head, library) != nullptr){
            cout << p->info.path << '\n';
        }
        p = p->next;
    }
}

void showStats(elfList EL, symList SL, relList RL){
    uint imports = 0;
    uint exports = 0;
    uint needed = 0;
    adrRel p = RL.head;
    while (p != nullptr){
        if (p->info.origin == "Scanned"){
            if (p->info.roles == "IMPORT"){
                imports++;
            }else if (p->info.roles == "EXPORT"){
                exports++;
            }
        }
        p = p->next;
    }
    adrElf q = EL.head;
    while (q != nullptr){
        if (q->info.origin == "Scanned"){
            needed += q->info.needed.size;
        }
        q = q->next;
    }
    cout << "ELF objects: " << EL.size << '\n'
        << "Symbol names: " << SL.size << '\n'
        << "Scanned import relations: " << imports << '\n'
        << "Scanned export relations: " << exports << '\n'
        << "Declared library dependencies: " << needed << '\n';
}
