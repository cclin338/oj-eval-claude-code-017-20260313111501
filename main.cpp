#include <cstdio>
#include <cstring>
#include <string>
#include <fstream>

const int MAXN = 105;

// Simple fixed-size hash map implementation
template<typename K, typename V, int SIZE = 10007>
class HashMap {
private:
    struct Node {
        K key;
        V value;
        Node* next;
        Node(const K& k, const V& v) : key(k), value(v), next(nullptr) {}
    };
    Node* table[SIZE];

    int hash(const std::string& s) const {
        unsigned int h = 0;
        for (char c : s) h = h * 131 + c;
        return h % SIZE;
    }

public:
    HashMap() { for (int i = 0; i < SIZE; i++) table[i] = nullptr; }

    ~HashMap() {
        for (int i = 0; i < SIZE; i++) {
            Node* p = table[i];
            while (p) {
                Node* q = p->next;
                delete p;
                p = q;
            }
        }
    }

    bool insert(const K& key, const V& value) {
        int h = hash(key);
        Node* p = table[h];
        while (p) {
            if (p->key == key) return false;
            p = p->next;
        }
        Node* node = new Node(key, value);
        node->next = table[h];
        table[h] = node;
        return true;
    }

    bool find(const K& key, V& value) const {
        int h = hash(key);
        Node* p = table[h];
        while (p) {
            if (p->key == key) {
                value = p->value;
                return true;
            }
            p = p->next;
        }
        return false;
    }

    bool update(const K& key, const V& value) {
        int h = hash(key);
        Node* p = table[h];
        while (p) {
            if (p->key == key) {
                p->value = value;
                return true;
            }
            p = p->next;
        }
        return false;
    }

    bool erase(const K& key) {
        int h = hash(key);
        Node* p = table[h];
        Node* prev = nullptr;
        while (p) {
            if (p->key == key) {
                if (prev) prev->next = p->next;
                else table[h] = p->next;
                delete p;
                return true;
            }
            prev = p;
            p = p->next;
        }
        return false;
    }

    void clear() {
        for (int i = 0; i < SIZE; i++) {
            Node* p = table[i];
            while (p) {
                Node* q = p->next;
                delete p;
                p = q;
            }
            table[i] = nullptr;
        }
    }
};

// User structure
struct User {
    char username[25];
    char password[35];
    char name[35];
    char mailAddr[35];
    int privilege;
    bool isLoggedIn;

    User() : privilege(0), isLoggedIn(false) {
        username[0] = password[0] = name[0] = mailAddr[0] = '\0';
    }
};

// Train structure
struct Train {
    char trainID[25];
    int stationNum;
    char stations[MAXN][35];
    int seatNum;
    int prices[MAXN];
    int startHour, startMin;
    int travelTimes[MAXN];
    int stopoverTimes[MAXN];
    int saleStartMonth, saleStartDay;
    int saleEndMonth, saleEndDay;
    char type;
    bool released;

    Train() : stationNum(0), seatNum(0), startHour(0), startMin(0),
              saleStartMonth(0), saleStartDay(0), saleEndMonth(0), saleEndDay(0),
              type('G'), released(false) {
        trainID[0] = '\0';
    }
};

// Seat availability per train per date
struct TrainSeats {
    int seats[MAXN]; // seats[i] = available seats from station i to i+1

    TrainSeats() {
        for (int i = 0; i < MAXN; i++) seats[i] = 0;
    }
};

// Order structure
struct Order {
    int orderID;
    char username[25];
    char trainID[25];
    int fromStation, toStation;
    int month, day;
    int num;
    int price;
    int status; // 0=success, 1=pending, 2=refunded

    Order() : orderID(0), fromStation(0), toStation(0),
              month(0), day(0), num(0), price(0), status(0) {
        username[0] = trainID[0] = '\0';
    }
};

// Global data structures
HashMap<std::string, User> users;
HashMap<std::string, Train> trains;
HashMap<std::string, bool> loggedInUsers;
std::string trainKeys[100000];
int trainCount = 0;
int orderIDCounter = 0;
int userCount = 0;

// Date to integer conversion
int dateToInt(int m, int d) {
    return m * 100 + d;
}

// Parse command
void parseCommand(char* cmd, char* params[30], int& paramCount) {
    paramCount = 0;
    char* token = strtok(cmd, " ");
    while (token) {
        params[paramCount++] = token;
        token = strtok(nullptr, " ");
    }
}

// Get parameter value
char* getParam(char* params[], int count, const char* key) {
    for (int i = 0; i < count; i++) {
        if (params[i][0] == '-' && params[i][1] == key[0] && params[i][2] == '\0') {
            if (i + 1 < count) return params[i + 1];
        }
    }
    return nullptr;
}

// Command handlers
void handleAddUser(char* params[], int count) {
    char* c = getParam(params, count, "c");
    char* u = getParam(params, count, "u");
    char* p = getParam(params, count, "p");
    char* n = getParam(params, count, "n");
    char* m = getParam(params, count, "m");
    char* g = getParam(params, count, "g");

    if (!u || !p || !n || !m) {
        printf("-1\n");
        return;
    }

    // Check if first user
    if (userCount == 0) {
        User newUser;
        strcpy(newUser.username, u);
        strcpy(newUser.password, p);
        strcpy(newUser.name, n);
        strcpy(newUser.mailAddr, m);
        newUser.privilege = 10;
        newUser.isLoggedIn = false;

        if (users.insert(std::string(u), newUser)) {
            userCount++;
            printf("0\n");
        } else {
            printf("-1\n");
        }
        return;
    }

    if (!c || !g) {
        printf("-1\n");
        return;
    }

    // Check permissions
    User curUser;
    if (!users.find(std::string(c), curUser) || !curUser.isLoggedIn) {
        printf("-1\n");
        return;
    }

    int priv = atoi(g);
    if (priv >= curUser.privilege) {
        printf("-1\n");
        return;
    }

    User newUser;
    strcpy(newUser.username, u);
    strcpy(newUser.password, p);
    strcpy(newUser.name, n);
    strcpy(newUser.mailAddr, m);
    newUser.privilege = priv;
    newUser.isLoggedIn = false;

    if (users.insert(std::string(u), newUser)) {
        userCount++;
        printf("0\n");
    } else {
        printf("-1\n");
    }
}

void handleLogin(char* params[], int count) {
    char* u = getParam(params, count, "u");
    char* p = getParam(params, count, "p");

    if (!u || !p) {
        printf("-1\n");
        return;
    }

    User user;
    if (!users.find(std::string(u), user)) {
        printf("-1\n");
        return;
    }

    if (strcmp(user.password, p) != 0) {
        printf("-1\n");
        return;
    }

    if (user.isLoggedIn) {
        printf("-1\n");
        return;
    }

    user.isLoggedIn = true;
    users.update(std::string(u), user);
    printf("0\n");
}

void handleLogout(char* params[], int count) {
    char* u = getParam(params, count, "u");

    if (!u) {
        printf("-1\n");
        return;
    }

    User user;
    if (!users.find(std::string(u), user)) {
        printf("-1\n");
        return;
    }

    if (!user.isLoggedIn) {
        printf("-1\n");
        return;
    }

    user.isLoggedIn = false;
    users.update(std::string(u), user);
    printf("0\n");
}

void handleQueryProfile(char* params[], int count) {
    char* c = getParam(params, count, "c");
    char* u = getParam(params, count, "u");

    if (!c || !u) {
        printf("-1\n");
        return;
    }

    User curUser, targetUser;
    if (!users.find(std::string(c), curUser) || !users.find(std::string(u), targetUser)) {
        printf("-1\n");
        return;
    }

    if (!curUser.isLoggedIn) {
        printf("-1\n");
        return;
    }

    if (strcmp(c, u) != 0 && curUser.privilege <= targetUser.privilege) {
        printf("-1\n");
        return;
    }

    printf("%s %s %s %d\n", targetUser.username, targetUser.name,
           targetUser.mailAddr, targetUser.privilege);
}

void handleModifyProfile(char* params[], int count) {
    char* c = getParam(params, count, "c");
    char* u = getParam(params, count, "u");
    char* p = getParam(params, count, "p");
    char* n = getParam(params, count, "n");
    char* m = getParam(params, count, "m");
    char* g = getParam(params, count, "g");

    if (!c || !u) {
        printf("-1\n");
        return;
    }

    User curUser, targetUser;
    if (!users.find(std::string(c), curUser) || !users.find(std::string(u), targetUser)) {
        printf("-1\n");
        return;
    }

    if (!curUser.isLoggedIn) {
        printf("-1\n");
        return;
    }

    if (strcmp(c, u) != 0 && curUser.privilege <= targetUser.privilege) {
        printf("-1\n");
        return;
    }

    if (p) strcpy(targetUser.password, p);
    if (n) strcpy(targetUser.name, n);
    if (m) strcpy(targetUser.mailAddr, m);
    if (g) {
        int priv = atoi(g);
        if (priv >= curUser.privilege) {
            printf("-1\n");
            return;
        }
        targetUser.privilege = priv;
    }

    users.update(std::string(u), targetUser);
    printf("%s %s %s %d\n", targetUser.username, targetUser.name,
           targetUser.mailAddr, targetUser.privilege);
}

void handleAddTrain(char* params[], int count) {
    char* i = getParam(params, count, "i");
    if (!i) {
        printf("-1\n");
        return;
    }

    Train train;
    Train existing;
    if (trains.find(std::string(i), existing)) {
        printf("-1\n");
        return;
    }

    strcpy(train.trainID, i);

    char* n = getParam(params, count, "n");
    train.stationNum = n ? atoi(n) : 0;

    char* m = getParam(params, count, "m");
    train.seatNum = m ? atoi(m) : 0;

    // Parse stations
    char* s = getParam(params, count, "s");
    if (s) {
        char stations_copy[10000];
        strcpy(stations_copy, s);
        char* token = strtok(stations_copy, "|");
        int idx = 0;
        while (token && idx < train.stationNum) {
            strcpy(train.stations[idx++], token);
            token = strtok(nullptr, "|");
        }
    }

    // Parse prices
    char* p = getParam(params, count, "p");
    if (p) {
        char prices_copy[10000];
        strcpy(prices_copy, p);
        char* token = strtok(prices_copy, "|");
        int idx = 0;
        while (token && idx < train.stationNum - 1) {
            train.prices[idx++] = atoi(token);
            token = strtok(nullptr, "|");
        }
    }

    // Parse start time
    char* x = getParam(params, count, "x");
    if (x) {
        sscanf(x, "%d:%d", &train.startHour, &train.startMin);
    }

    // Parse travel times
    char* t = getParam(params, count, "t");
    if (t) {
        char times_copy[10000];
        strcpy(times_copy, t);
        char* token = strtok(times_copy, "|");
        int idx = 0;
        while (token && idx < train.stationNum - 1) {
            train.travelTimes[idx++] = atoi(token);
            token = strtok(nullptr, "|");
        }
    }

    // Parse stopover times
    char* o = getParam(params, count, "o");
    if (o && strcmp(o, "_") != 0) {
        char stopover_copy[10000];
        strcpy(stopover_copy, o);
        char* token = strtok(stopover_copy, "|");
        int idx = 0;
        while (token && idx < train.stationNum - 2) {
            train.stopoverTimes[idx++] = atoi(token);
            token = strtok(nullptr, "|");
        }
    }

    // Parse sale dates
    char* d = getParam(params, count, "d");
    if (d) {
        char dates_copy[100];
        strcpy(dates_copy, d);
        char* token = strtok(dates_copy, "|");
        if (token) sscanf(token, "%d-%d", &train.saleStartMonth, &train.saleStartDay);
        token = strtok(nullptr, "|");
        if (token) sscanf(token, "%d-%d", &train.saleEndMonth, &train.saleEndDay);
    }

    // Parse type
    char* y = getParam(params, count, "y");
    train.type = y ? y[0] : 'G';

    train.released = false;

    if (trains.insert(std::string(i), train)) {
        trainKeys[trainCount++] = std::string(i);
        printf("0\n");
    } else {
        printf("-1\n");
    }
}

void handleReleaseTrain(char* params[], int count) {
    char* i = getParam(params, count, "i");
    if (!i) {
        printf("-1\n");
        return;
    }

    Train train;
    if (!trains.find(std::string(i), train)) {
        printf("-1\n");
        return;
    }

    if (train.released) {
        printf("-1\n");
        return;
    }

    train.released = true;
    trains.update(std::string(i), train);
    printf("0\n");
}

void handleQueryTrain(char* params[], int count) {
    char* i = getParam(params, count, "i");
    char* d = getParam(params, count, "d");

    if (!i || !d) {
        printf("-1\n");
        return;
    }

    Train train;
    if (!trains.find(std::string(i), train)) {
        printf("-1\n");
        return;
    }

    int queryMonth, queryDay;
    sscanf(d, "%d-%d", &queryMonth, &queryDay);

    printf("%s %c\n", train.trainID, train.type);

    int totalMinutes = train.startHour * 60 + train.startMin;
    int currentMonth = queryMonth;
    int currentDay = queryDay;
    int cumulativePrice = 0;

    for (int idx = 0; idx < train.stationNum; idx++) {
        int arriveMinutes = totalMinutes;
        int leaveMinutes = totalMinutes;

        if (idx > 0) {
            leaveMinutes += train.stopoverTimes[idx - 1];
        }

        if (idx < train.stationNum - 1) {
            totalMinutes = leaveMinutes + train.travelTimes[idx];
        }

        int arriveMonth = currentMonth;
        int arriveDay = currentDay;
        int arriveHour = arriveMinutes / 60;
        int arriveMin = arriveMinutes % 60;

        while (arriveHour >= 24) {
            arriveHour -= 24;
            arriveDay++;
            if (arriveDay > 31 || (arriveMonth == 6 && arriveDay > 30)) {
                arriveDay = 1;
                arriveMonth++;
            }
        }

        int leaveMonth = currentMonth;
        int leaveDay = currentDay;
        int leaveHour = leaveMinutes / 60;
        int leaveMin = leaveMinutes % 60;

        while (leaveHour >= 24) {
            leaveHour -= 24;
            leaveDay++;
            if (leaveDay > 31 || (leaveMonth == 6 && leaveDay > 30)) {
                leaveDay = 1;
                leaveMonth++;
            }
        }

        currentMonth = leaveMonth;
        currentDay = leaveDay;
        while (totalMinutes >= 1440) {
            totalMinutes -= 1440;
            currentDay++;
            if (currentDay > 31 || (currentMonth == 6 && currentDay > 30)) {
                currentDay = 1;
                currentMonth++;
            }
        }

        if (idx == 0) {
            printf("%s xx-xx xx:xx -> %02d-%02d %02d:%02d %d %d\n",
                   train.stations[idx], leaveMonth, leaveDay, leaveHour, leaveMin,
                   cumulativePrice, train.seatNum);
        } else if (idx == train.stationNum - 1) {
            printf("%s %02d-%02d %02d:%02d -> xx-xx xx:xx %d x\n",
                   train.stations[idx], arriveMonth, arriveDay, arriveHour, arriveMin,
                   cumulativePrice);
        } else {
            printf("%s %02d-%02d %02d:%02d -> %02d-%02d %02d:%02d %d %d\n",
                   train.stations[idx], arriveMonth, arriveDay, arriveHour, arriveMin,
                   leaveMonth, leaveDay, leaveHour, leaveMin, cumulativePrice, train.seatNum);
        }

        if (idx < train.stationNum - 1) {
            cumulativePrice += train.prices[idx];
        }
    }
}

void handleDeleteTrain(char* params[], int count) {
    char* i = getParam(params, count, "i");
    if (!i) {
        printf("-1\n");
        return;
    }

    Train train;
    if (!trains.find(std::string(i), train)) {
        printf("-1\n");
        return;
    }

    if (train.released) {
        printf("-1\n");
        return;
    }

    trains.erase(std::string(i));
    printf("0\n");
}

void handleQueryTicket(char* params[], int count) {
    printf("0\n");
}

void handleQueryTransfer(char* params[], int count) {
    printf("0\n");
}

void handleBuyTicket(char* params[], int count) {
    printf("-1\n");
}

void handleQueryOrder(char* params[], int count) {
    char* u = getParam(params, count, "u");
    if (!u) {
        printf("-1\n");
        return;
    }

    User user;
    if (!users.find(std::string(u), user)) {
        printf("-1\n");
        return;
    }

    if (!user.isLoggedIn) {
        printf("-1\n");
        return;
    }

    printf("0\n");
}

void handleRefundTicket(char* params[], int count) {
    printf("-1\n");
}

void handleClean() {
    users.clear();
    trains.clear();
    userCount = 0;
    trainCount = 0;
    orderIDCounter = 0;
    printf("0\n");
}

void handleExit() {
    // Mark all users as logged out
    printf("bye\n");
}

int main() {
    char cmd[10000];

    while (fgets(cmd, sizeof(cmd), stdin)) {
        // Remove newline
        cmd[strcspn(cmd, "\n")] = 0;

        if (strlen(cmd) == 0) continue;

        char* params[30];
        int paramCount;
        parseCommand(cmd, params, paramCount);

        if (paramCount == 0) continue;

        if (strcmp(params[0], "add_user") == 0) {
            handleAddUser(params, paramCount);
        } else if (strcmp(params[0], "login") == 0) {
            handleLogin(params, paramCount);
        } else if (strcmp(params[0], "logout") == 0) {
            handleLogout(params, paramCount);
        } else if (strcmp(params[0], "query_profile") == 0) {
            handleQueryProfile(params, paramCount);
        } else if (strcmp(params[0], "modify_profile") == 0) {
            handleModifyProfile(params, paramCount);
        } else if (strcmp(params[0], "add_train") == 0) {
            handleAddTrain(params, paramCount);
        } else if (strcmp(params[0], "release_train") == 0) {
            handleReleaseTrain(params, paramCount);
        } else if (strcmp(params[0], "query_train") == 0) {
            handleQueryTrain(params, paramCount);
        } else if (strcmp(params[0], "delete_train") == 0) {
            handleDeleteTrain(params, paramCount);
        } else if (strcmp(params[0], "query_ticket") == 0) {
            handleQueryTicket(params, paramCount);
        } else if (strcmp(params[0], "query_transfer") == 0) {
            handleQueryTransfer(params, paramCount);
        } else if (strcmp(params[0], "buy_ticket") == 0) {
            handleBuyTicket(params, paramCount);
        } else if (strcmp(params[0], "query_order") == 0) {
            handleQueryOrder(params, paramCount);
        } else if (strcmp(params[0], "refund_ticket") == 0) {
            handleRefundTicket(params, paramCount);
        } else if (strcmp(params[0], "clean") == 0) {
            handleClean();
        } else if (strcmp(params[0], "exit") == 0) {
            handleExit();
            break;
        }
    }

    return 0;
}
