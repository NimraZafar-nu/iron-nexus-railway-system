#include "m1.h"
#include "m2.h"
#include "m3.h"
#include "m4.h"
#include "m5.h"
#include "storage.h"

#include <iostream>
#include <string>
using namespace std;

// color and STYLE CODES

#define RST   "\033[0m"
#define BOLD  "\033[1m"
#define DIM   "\033[2m"
#define UL    "\033[4m"

// Foreground colors
#define RED   "\033[31m"
#define GRN   "\033[32m"
#define CYN   "\033[36m"
#define WHT   "\033[37m"

// Bright foreground
#define BRED  "\033[91m"
#define BGRN  "\033[92m"
#define BCYN  "\033[93m"
#define BBLU  "\033[94m"
#define BCYN  "\033[96m"

#define OK(msg)   cout << BGRN " ok " RST << msg << endl;
#define ERR(msg)  cout << BRED " [ERROR] " RST << msg << endl;
#define WARN(msg) cout << BCYN " [WARN]  " RST << msg <<endl;
#define INFO(msg) cout << BCYN " [INFO]  " RST << msg <<endl;
#define LOG(msg)  cout << DIM  "   [LOG]   " RST << msg << endl;


static const int MAX_TRAINS = 50000;

Coaches        trainCoaches[MAX_TRAINS + 1];
Seating        trainSeats[MAX_TRAINS + 1];
RailwayNetwork network;
int inputNumber(const string& message) {
    int value;

    while (true) {
        cout << CYN << message << RST;

        if (cin >> value) {
            cin.ignore();
            return value;
        }

        cin.clear();
        cin.ignore(1000, '\n');

        ERR("Invalid input. Please enter a NUMBER only.");
    }
}


bool trainExists(int id) {
    if (id < 1 || id > MAX_TRAINS) return false;
    if (root == NULL) return false;
    return (findTrain(root, id) != nullptr);
}

void clearScreen() {
    cout << "\033[2J\033[H";
}

void printBanner(const string& title, const char* color = CYN) {
    int w = (int)title.size() + 4;
    string bar(w, '=');

    cout << "\n" << color << BOLD
        << "  |" << bar << "|\n"
        << "  |  " << title << "  |\n"
        << "  |" << bar << "|\n"
        << RST << endl;
}

void menuItem(const string& key, const string& label, const char* kColor = BOLD CYN) {
    cout << "    " << kColor << BOLD << "[" << key << "]" << RST
        << "  " << label << endl;
}


// M1 train registry


void menuTrains() {
    int choice;
    do {
        printBanner("MODULE 1 Train Registry", CYN);
        menuItem("1", "Add Train");
        menuItem("2", "Delete Train");
        menuItem("3", "Find Train");
        menuItem("4", "Display All Trains (Inorder)");
        menuItem("5", "Display All Trains (Preorder)");
        menuItem("6", "Display All Trains (Postorder)");
        menuItem("7", "Show Active Train Count");
        menuItem("0", "Back", RED);
        choice = inputNumber("  Choice: ");
        cout << endl;

        // add train
        if (choice == 1) {
            int    id, coaches;
            string name;
            cout << CYN "  Train ID   (1-" << MAX_TRAINS << "): " RST;
            cin >> id;      cin.ignore();
            cout << CYN "  Train Name : " RST;
            getline(cin, name);
            cout << CYN "  No. of Coaches : " RST;
            cin >> coaches; cin.ignore();

            if (id < 1 || id > MAX_TRAINS) {
                ERR("ID must be between 1 and " + to_string(MAX_TRAINS) + ".");
                continue;
            }
            if (root != NULL && is_dup(root, id)) {
                ERR("Train ID " + to_string(id) + " already exists.");
                continue;
            }

            root = insert_train(root, id, name, coaches);
            OK("Train " + to_string(id) + " [" + name + "] added successfully.");

            LogEntry e;
            e.type = ADD_TRAIN;
            e.train_id = id;
            e.train_name = name;
            e.coach_count = coaches;
            logger.recordAction(e);
        }

        //del train
        else if (choice == 2) {
            int id;
            cout << CYN "  Train ID to delete: " RST;
            cin >> id; cin.ignore();

            if (root == NULL) { ERR("No trains exist."); continue; }
            Node* node = findTrain(root, id);
            if (node == nullptr) { ERR("Train " + to_string(id) + " not found."); continue; }

            string savedName = node->data.name;
            int    savedCoach = node->data.coach_count;

            root = del_train(root, id);

            Coach* c = trainCoaches[id].head;
            while (c != nullptr) { Coach* nx = c->next; delete c; c = nx; }
            trainCoaches[id].head = nullptr;
            trainCoaches[id].tail = nullptr;

            OK("Train " + to_string(id) + " [" + savedName + "] deleted (coaches cleared).");

            LogEntry e;
            e.type = DELETE_TRAIN;
            e.train_id = id;
            e.train_name = savedName;
            e.coach_count = savedCoach;
            logger.recordAction(e);
        }

        // find
        else if (choice == 3) {
            int id;
            cout << CYN "  Train ID to find: " RST;
            cin >> id; cin.ignore();

            if (root == NULL) { INFO("No trains in the system."); continue; }
            Node* node = findTrain(root, id);
            if (node == nullptr) {
                WARN("Train " + to_string(id) + " does not exist.");
            }
            else {

                cout << "    " << BOLD << "ID     : " << RST << BGRN << node->data.id << RST << endl;
                cout << "    " << BOLD << "Name   : " << RST << WHT << node->data.name << RST << endl;
                cout << "    " << BOLD << "Coaches: " << RST << BCYN << node->data.coach_count << RST << endl;

            }
        }

        // disply
        else if (choice == 4) {
            if (root == NULL) { INFO("No trains to display."); continue; }

            cout << "    " << BOLD << CYN
                << "  ID    Name                  Coaches\n" << RST;
            cout << "    " << DIM << "  ----  --------------------  -------\n" << RST;
            inorder(root);

        }
        else if (choice == 5) {
            if (root == NULL) { INFO("No trains to display."); continue; }
            cout << "\n    " << BOLD CYN "--- Preorder ---\n" RST;
            preorder(root);
        }
        else if (choice == 6) {
            if (root == NULL) { INFO("No trains to display."); continue; }
            cout << "\n    " << BOLD CYN "--- Postorder ---\n" RST;
            postorder(root);
        }
        else if (choice == 7) {
            cout << "    " BOLD "Active trains: " RST BGRN << active_train << RST << endl;
        }

    } while (choice != 0);
}


// M2 coach management


bool coachExists(Coaches& cl, int cid) {
    Coach* t = cl.head;
    while (t != nullptr) {
        if (t->coach_id == cid) return true;
        t = t->next;
    }
    return false;
}

void menuCoaches() {
    int choice;
    do {
        printBanner("MODULE 2 Coach Management", CYN);
        menuItem("1", "Add VIP Coach ");
        menuItem("2", "Add Upper Economy Coach ");
        menuItem("3", "Add Lower Economy Coach ");
        menuItem("4", "Remove Coach");
        menuItem("5", "Display Coaches  (Front -> Rear)");
        menuItem("6", "Display Coaches  (Rear -> Front)");
        menuItem("7", "Reverse Coach List");
        menuItem("0", "Back", RED);
        choice = inputNumber("  Choice: ");
        cout << "\n";

        if (choice == 0) break;

        int tid;
        cout << CYN "  Train ID: " RST;
        cin >> tid; cin.ignore();

        if (!trainExists(tid)) {
            ERR("Train " + to_string(tid) + " does not exist.");
            continue;
        }

        Node* trainNode = findTrain(root, tid);
        int   capacity = (trainNode != nullptr) ? trainNode->data.coach_count : -1;

        // add front
        if (choice == 1) {
            int cid;
            cout << CYN "  Coach ID to add at front: " RST;
            cin >> cid; cin.ignore();

            if (coachExists(trainCoaches[tid], cid)) {
                ERR("Coach " + to_string(cid) + " already exists in this train.");
                continue;
            }
            if (!trainCoaches[tid].insert_at_front(cid, capacity)) continue;

            OK("Coach " + to_string(cid) + " added at front of Train " + to_string(tid) + ".");

            LogEntry e;
            e.type = ADD_COACH; e.train_id = tid;
            e.coach_id = cid;   e.after_coach_id = -1;
            logger.recordAction(e);
        }

        // add mid
        else if (choice == 2) {
            int cid, after;
            cout << CYN "  Coach ID to add      : " RST; cin >> cid;   cin.ignore();
            cout << CYN "  Insert after Coach ID: " RST; cin >> after; cin.ignore();

            if (coachExists(trainCoaches[tid], cid)) {
                ERR("Coach " + to_string(cid) + " already exists in this train.");
                continue;
            }
            if (!coachExists(trainCoaches[tid], after)) {
                ERR("Coach " + to_string(after) + " (target) not found in this train.");
                continue;
            }
            if (!trainCoaches[tid].insert_in_middle(cid, after, capacity)) continue;

            OK("Coach " + to_string(cid) + " added after Coach " + to_string(after)
                + " in Train " + to_string(tid) + ".");

            LogEntry e;
            e.type = ADD_COACH; e.train_id = tid;
            e.coach_id = cid;   e.after_coach_id = after;
            logger.recordAction(e);
        }

        //add end

        else if (choice == 3) {
            int cid;
            cout << CYN "  Coach ID to add at end: " RST; cin >> cid; cin.ignore();

            if (coachExists(trainCoaches[tid], cid)) {
                ERR("Coach " + to_string(cid) + " already exists in this train.");
                continue;
            }
            if (!trainCoaches[tid].insert_at_end(cid, capacity)) continue;

            OK("Coach " + to_string(cid) + " added at end of Train " + to_string(tid) + ".");

            LogEntry e;
            e.type = ADD_COACH; e.train_id = tid;
            e.coach_id = cid;   e.after_coach_id = -2;
            logger.recordAction(e);
        }

        //remove
        else if (choice == 4) {
            int cid;
            cout << CYN "  Coach ID to remove: " RST; cin >> cid; cin.ignore();

            if (!coachExists(trainCoaches[tid], cid)) {
                ERR("Coach " + to_string(cid) + " not found in Train " + to_string(tid) + ".");
                continue;
            }

            int after_cid = -1;
            Coach* c = trainCoaches[tid].head;
            while (c != nullptr) {
                if (c->coach_id == cid) {
                    if (c->prev != nullptr)       after_cid = c->prev->coach_id;
                    else if (c->next == nullptr)  after_cid = -2;
                    break;
                }
                c = c->next;
            }

            trainCoaches[tid].remove_coach(cid);
            OK("Coach " + to_string(cid) + " removed from Train " + to_string(tid) + ".");

            LogEntry e;
            e.type = REMOVE_COACH; e.train_id = tid;
            e.coach_id = cid;      e.after_coach_id = after_cid;
            logger.recordAction(e);
        }

        // disp forward
        else if (choice == 5) {
            if (trainCoaches[tid].head == nullptr) {
                INFO("Train " + to_string(tid) + " has no coaches.");
                continue;
            }
            cout << "\n    " << BOLD CYN "Train " << tid << " — Front -> Rear: " RST << endl;
            cout << "    ";
            Coach* t = trainCoaches[tid].head;
            while (t != nullptr) {
                cout << BCYN "[" << t->coach_id << "]" RST;
                if (t->next != nullptr) cout << DIM " -> " RST;
                t = t->next;
            }
            cout << endl;
        }

        // disp back
        else if (choice == 6) {
            if (trainCoaches[tid].tail == nullptr) {
                INFO("Train " + to_string(tid) + " has no coaches.");
                continue;
            }
            cout << "\n    " << BOLD CYN "Train " << tid << " — Rear -> Front: " RST << endl;
            cout << "    ";
            Coach* t = trainCoaches[tid].tail;
            while (t != nullptr) {
                cout << BCYN "[" << t->coach_id << "]" RST;
                if (t->prev != nullptr) cout << DIM " --> " RST;
                t = t->prev;
            }
            cout << endl;
        }

        // reverse
        else if (choice == 7) {
            trainCoaches[tid].reverse();
            OK("Coach list of Train " + to_string(tid) + " reversed.");
        }

    } while (choice != 0);
}


// MODULE 3 — Railway Network


void initCities() {
    network.add_city(0, "Karachi");
    network.add_city(1, "Lahore");
    network.add_city(2, "Islamabad");
    network.add_city(3, "Rawalpindi");
    network.add_city(4, "Peshawar");
    network.add_city(5, "Quetta");
    network.add_city(6, "Multan");
    network.add_city(7, "Faisalabad");
    network.add_city(8, "Hyderabad");
    network.add_city(9, "Sukkur");
    network.add_city(10, "Gujranwala");
    network.add_city(11, "Sialkot");
    network.add_city(12, "Bahawalpur");
    network.add_city(13, "Sargodha");
    network.add_city(14, "Rahim Yar Khan");
}

void printCityList() {
    cout << "\n    " << BOLD CYN "City Index Reference: " << RST << endl;
    for (int i = 0; i < RailwayNetwork::size; i++) {
        if (network.cities[i] != "")
            cout << "    " DIM "[" RST BCYN << i << DIM "]" RST
            << "  " << network.cities[i] << endl;
    }
    cout << endl;
}

void menuNetwork() {
    int choice;
    do {
        printBanner("MODULE 3 Railway Network", CYN);
        menuItem("1", "Show City List");
        menuItem("2", "Add Route");
        menuItem("3", "Remove Route");
        menuItem("4", "Find Shortest Path");
        menuItem("5", "Display Full Network");
        menuItem("0", "Back", RED);
        choice = inputNumber("  Choice: ");
        cout << endl;

        if (choice == 1) {
            printCityList();
        }
        else if (choice == 2) {
            int    s, e;
            double dist;
            printCityList();
            cout << CYN "  Start city index : " RST; cin >> s;    cin.ignore();
            cout << CYN "  End   city index : " RST; cin >> e;    cin.ignore();
            cout << CYN "  Distance (km)    : " RST; cin >> dist; cin.ignore();
            network.add_route(s, e, dist);
            OK("Route added: " + network.cities[s] + " ↔ " + network.cities[e]
                + "  (" + to_string((int)dist) + " km)");

            LogEntry le;
            le.type = ADD_ROUTE;
            le.route_start = s; le.route_end = e; le.route_distance = dist;
            logger.recordAction(le);
        }
        else if (choice == 3) {
            int s, e;
            printCityList();
            cout << CYN "  Start city index: " RST; cin >> s; cin.ignore();
            cout << CYN "  End   city index: " RST; cin >> e; cin.ignore();

            double savedDist = 0.0;
            Route* r = network.routes[s];
            while (r != nullptr) {
                if (r->des_index == e) { savedDist = r->distance; break; }
                r = r->next;
            }

            network.remove_route(s, e);
            OK("Route removed: " + network.cities[s] + " ↔ " + network.cities[e]);

            LogEntry le;
            le.type = REMOVE_ROUTE;
            le.route_start = s; le.route_end = e; le.route_distance = savedDist;
            logger.recordAction(le);
        }
        else if (choice == 4) {
            int s, e;
            printCityList();
            cout << CYN "  From city index: " RST; cin >> s; cin.ignore();
            cout << CYN "  To   city index: " RST; cin >> e; cin.ignore();
            cout << endl;
            network.shortest_path(s, e);
            cout << endl;
        }
        else if (choice == 5) {
            cout << "\n    " BOLD CYN "Full Network: " RST << endl;

            network.display_network();

        }

    } while (choice != 0);
}


// M4 seat manage


void menuSeating() {
    int choice;
    do {
        printBanner("MODULE 4 Seat Management", CYN);
        menuItem("1", "Add Seat");
        menuItem("2", "Book Seat");
        menuItem("3", "Cancel Booking");
        menuItem("4", "Search Seat");
        menuItem("5", "Display All Seats (Ordered)");
        menuItem("6", "Delete Seat  " DIM "(permanent)" RST);
        menuItem("0", "Back", RED);
        choice = inputNumber("  Choice: ");
        cout << endl;

        if (choice == 0) break;

        int tid;
        cout << CYN "  Train ID: " RST;
        cin >> tid; cin.ignore();

        if (!trainExists(tid)) {
            ERR("Train " + to_string(tid) + " does not exist.");
            continue;
        }

        if (choice == 1) {
            int seat;
            cout << CYN "  Seat number to add: " RST; cin >> seat; cin.ignore();

            if (trainSeats[tid].search_seat(seat) != nullptr) {
                ERR("Seat " + to_string(seat) + " already exists.");
                continue;
            }
            trainSeats[tid].add_seat(seat);
            OK("Seat " + to_string(seat) + " added to Train " + to_string(tid) + ".");

            LogEntry e;
            e.type = ADD_SEAT; e.train_id = tid;
            e.seat_number = seat; e.seat_booked = false;
            logger.recordAction(e);
        }
        else if (choice == 2) {
            int seat;
            cout << CYN "  Seat number to book: " RST; cin >> seat; cin.ignore();

            Seat* s = trainSeats[tid].search_seat(seat);
            if (s == nullptr) { ERR("Seat " + to_string(seat) + " not found."); continue; }
            if (s->booked) { WARN("Seat " + to_string(seat) + " is already booked."); continue; }

            trainSeats[tid].book_seat(seat);
            OK("Seat " + to_string(seat) + " booked on Train " + to_string(tid) + ".");

            LogEntry e;
            e.type = BOOK_SEAT; e.train_id = tid; e.seat_number = seat;
            logger.recordAction(e);
        }
        else if (choice == 3) {
            int seat;
            cout << CYN "  Seat number to cancel: " RST; cin >> seat; cin.ignore();

            Seat* s = trainSeats[tid].search_seat(seat);
            if (s == nullptr) { ERR("Seat " + to_string(seat) + " not found."); continue; }
            if (!s->booked) { WARN("Seat " + to_string(seat) + " is not booked."); continue; }

            trainSeats[tid].cancel_seat(seat);
            OK("Booking for Seat " + to_string(seat) + " on Train " + to_string(tid) + " cancelled.");

            LogEntry e;
            e.type = CANCEL_SEAT; e.train_id = tid; e.seat_number = seat;
            logger.recordAction(e);
        }
        else if (choice == 4) {
            int seat;
            cout << CYN "  Seat number to search: " RST; cin >> seat; cin.ignore();

            Seat* s = trainSeats[tid].search_seat(seat);
            if (s == nullptr) {
                WARN("Seat " + to_string(seat) + " not found.");
            }
            else {
                cout << "    " BOLD "Seat   : " RST BCYN << s->seat_no << RST << endl;
                if (s->booked)
                    cout << "    " BOLD "Status : " RST BRED "BOOKED " RST << endl;
                else
                    cout << "    " BOLD "Status : " RST BGRN "Available " RST << endl;

            }
        }
        else if (choice == 5) {
            cout << "\n    " BOLD CYN "Seat No.   Status " RST << endl;
            cout << "    " DIM "--------   ------\n" RST;
            trainSeats[tid].display();
            cout << endl;
        }
        else if (choice == 6) {
            int seat;
            cout << BRED "  This permanently removes the seat. " RST << endl;
            cout << CYN "  Seat number to delete: " RST; cin >> seat; cin.ignore();

            Seat* s = trainSeats[tid].search_seat(seat);
            if (s == nullptr) { ERR("Seat " + to_string(seat) + " not found."); continue; }

            bool wasBooked = false;
            trainSeats[tid].delete_seat(seat, wasBooked);
            OK("Seat " + to_string(seat) + " permanently deleted from Train " + to_string(tid) + ".");

            LogEntry e;
            e.type = DELETE_SEAT; e.train_id = tid;
            e.seat_number = seat; e.seat_booked = wasBooked;
            logger.recordAction(e);
        }

    } while (choice != 0);
}


// M5 Logger


void applyUndo(const LogEntry& u) {
    switch (u.type) {

    case ADD_TRAIN:
        if (root != NULL && findTrain(root, u.train_id) != nullptr) {
            root = del_train(root, u.train_id);
            OK("Removed train " + to_string(u.train_id) + ".");
        }
        else {
            WARN("Train " + to_string(u.train_id) + " already gone - skipped.");
        }
        break;

    case DELETE_TRAIN:
        if (root == NULL || findTrain(root, u.train_id) == nullptr) {
            root = insert_train(root, u.train_id, u.train_name, u.coach_count);
            OK("Re-inserted train " + to_string(u.train_id) + ".");
        }
        else {
            WARN("Train " + to_string(u.train_id) + " already exists - skipped.");
        }
        break;

    case ADD_COACH:
        if (u.train_id != -1 && u.coach_id != -1) {
            trainCoaches[u.train_id].remove_coach(u.coach_id);
            OK("Removed coach " + to_string(u.coach_id)
                + " from train " + to_string(u.train_id) + ".");
        }
        break;

    case REMOVE_COACH:
        if (u.train_id != -1 && u.coach_id != -1) {
            if (u.after_coach_id == -1) trainCoaches[u.train_id].insert_at_front(u.coach_id);
            else if (u.after_coach_id == -2) trainCoaches[u.train_id].insert_at_end(u.coach_id);
            else trainCoaches[u.train_id].insert_in_middle(u.coach_id, u.after_coach_id);
            OK("Re-inserted coach " + to_string(u.coach_id)
                + " into train " + to_string(u.train_id) + ".");
        }
        break;

    case ADD_ROUTE:
        network.remove_route(u.route_start, u.route_end);
        OK("Removed route " + network.cities[u.route_start]
            + " ↔ " + network.cities[u.route_end] + ".");
        break;

    case REMOVE_ROUTE:
        network.add_route(u.route_start, u.route_end, u.route_distance);
        OK("Restored route " + network.cities[u.route_start]
            + " ↔ " + network.cities[u.route_end]
            + " (" + to_string((int)u.route_distance) + " km).");
        break;

    case BOOK_SEAT:
        if (u.train_id != -1 && u.seat_number != -1) {
            trainSeats[u.train_id].cancel_seat(u.seat_number);
            OK("Cancelled booking for seat " + to_string(u.seat_number)
                + " on train " + to_string(u.train_id) + ".");
        }
        break;

    case CANCEL_SEAT:
        if (u.train_id != -1 && u.seat_number != -1) {
            trainSeats[u.train_id].book_seat(u.seat_number);
            OK("Re-booked seat " + to_string(u.seat_number)
                + " on train " + to_string(u.train_id) + ".");
        }
        break;

    case ADD_SEAT:
        if (u.train_id != -1 && u.seat_number != -1) {
            bool dummy = false;
            if (trainSeats[u.train_id].search_seat(u.seat_number) != nullptr) {
                trainSeats[u.train_id].delete_seat(u.seat_number, dummy);
                OK("Deleted seat " + to_string(u.seat_number)
                    + " from train " + to_string(u.train_id) + ".");
            }
            else {
                WARN("Seat " + to_string(u.seat_number) + " already gone - skipped.");
            }
        }
        break;

    case DELETE_SEAT:
        if (u.train_id != -1 && u.seat_number != -1) {
            if (trainSeats[u.train_id].search_seat(u.seat_number) == nullptr) {
                trainSeats[u.train_id].add_seat(u.seat_number, u.seat_booked);
                string status = u.seat_booked ? "booked" : "unbooked";
                OK("Restored seat " + to_string(u.seat_number)
                    + " (" + status + ") to train " + to_string(u.train_id) + ".");
            }
            else {
                WARN("Seat " + to_string(u.seat_number) + " already exists - skipped.");
            }
        }
        break;

    default:
        WARN("Unhandled action type.");
    }
}

void applyRedo(const LogEntry& r) {
    switch (r.type) {

    case ADD_TRAIN:
        if (root == NULL || findTrain(root, r.train_id) == nullptr) {
            root = insert_train(root, r.train_id, r.train_name, r.coach_count);
            OK("Re-added train " + to_string(r.train_id) + ".");
        }
        break;

    case DELETE_TRAIN:
        if (root != NULL && findTrain(root, r.train_id) != nullptr) {
            root = del_train(root, r.train_id);
            OK("Re-deleted train " + to_string(r.train_id) + ".");
        }
        break;

    case ADD_COACH:
        if (r.train_id != -1 && r.coach_id != -1) {
            if (r.after_coach_id == -1) trainCoaches[r.train_id].insert_at_front(r.coach_id);
            else if (r.after_coach_id == -2) trainCoaches[r.train_id].insert_at_end(r.coach_id);
            else trainCoaches[r.train_id].insert_in_middle(r.coach_id, r.after_coach_id);
            OK("Re-added coach " + to_string(r.coach_id)
                + " to train " + to_string(r.train_id) + ".");
        }
        break;

    case REMOVE_COACH:
        if (r.train_id != -1 && r.coach_id != -1) {
            trainCoaches[r.train_id].remove_coach(r.coach_id);
            OK("Re-removed coach " + to_string(r.coach_id)
                + " from train " + to_string(r.train_id) + ".");
        }
        break;

    case ADD_ROUTE:
        network.add_route(r.route_start, r.route_end, r.route_distance);
        OK("Re-added route.");
        break;

    case REMOVE_ROUTE:
        network.remove_route(r.route_start, r.route_end);
        OK("Re-removed route.");
        break;

    case BOOK_SEAT:
        if (r.train_id != -1 && r.seat_number != -1) {
            trainSeats[r.train_id].book_seat(r.seat_number);
            OK("Re-booked seat " + to_string(r.seat_number)
                + " on train " + to_string(r.train_id) + ".");
        }
        break;

    case CANCEL_SEAT:
        if (r.train_id != -1 && r.seat_number != -1) {
            trainSeats[r.train_id].cancel_seat(r.seat_number);
            OK("Re-cancelled seat " + to_string(r.seat_number)
                + " on train " + to_string(r.train_id) + ".");
        }
        break;

    case ADD_SEAT:
        if (r.train_id != -1 && r.seat_number != -1) {
            if (trainSeats[r.train_id].search_seat(r.seat_number) == nullptr) {
                trainSeats[r.train_id].add_seat(r.seat_number, r.seat_booked);
                OK("Re-added seat " + to_string(r.seat_number)
                    + " to train " + to_string(r.train_id) + ".");
            }
        }
        break;

    case DELETE_SEAT:
        if (r.train_id != -1 && r.seat_number != -1) {
            bool dummy = false;
            if (trainSeats[r.train_id].search_seat(r.seat_number) != nullptr) {
                trainSeats[r.train_id].delete_seat(r.seat_number, dummy);
                OK("Re-deleted seat " + to_string(r.seat_number)
                    + " from train " + to_string(r.train_id) + ".");
            }
        }
        break;

    default:
        WARN("Unhandled action type.");
    }
}

void menuLogger() {
    int choice;
    do {
        printBanner("MODULE 5 Operation Logger", BCYN);

        // Live stack counters
        cout << "    " BOLD "Undo stack: " RST;
        int us = logger.undoSize();
        if (us == 0) cout << DIM "0 actions " RST << endl;
        else         cout << BCYN << us << " action(s)"  RST << endl;

        cout << "    " BOLD "Redo stack: " RST;
        int rs = logger.redoSize();
        if (rs == 0) cout << DIM "0 actions " RST << endl;
        else         cout << BCYN << rs << " action(s)" RST << endl;

        cout << endl;
        menuItem("1", "Show Recent Actions");
        menuItem("2", "Undo Last Action");
        menuItem("3", "Redo Last Undone Action");
        menuItem("4", "Clear All Logs");
        menuItem("0", "Back", RED);
        choice = inputNumber("  Choice: ");
        cout << endl;

        if (choice == 1) {
            int n;
            cout << CYN "  How many recent actions to show? " RST;
            cin >> n; cin.ignore();
            cout << endl;
            logger.showRecentActions(n);
            cout << endl;
        }
        else if (choice == 2) {
            if (!logger.canUndo()) {
                WARN("Nothing to undo.");
            }
            else {
                cout << CYN "  Undoing... " RST << endl;
                LogEntry u = logger.undo();
                if (u.sequence_id != 0) applyUndo(u);
            }
        }
        else if (choice == 3) {
            if (!logger.canRedo()) {
                WARN("Nothing to redo.");
            }
            else {
                cout << CYN "  Redoing..." RST << endl;
                LogEntry r = logger.redo();
                if (r.sequence_id != 0) applyRedo(r);
            }
        }
        else if (choice == 4) {
            cout << BRED " This will permanently clear all undo/redo history." RST << endl;
            cout << CYN "  Confirm? (y/n): " RST;
            char c; cin >> c; cin.ignore();
            if (c == 'y' || c == 'Y') {
                logger.clearLogs();
            }
            else {
                INFO("Clear cancelled.");
            }
        }

    } while (choice != 0);
}

// M6 storage


// Helper: print all loaded data after a load operation
static void printLoadedSummary(Node* avlRoot, Coaches trainCoaches[],
    RailwayNetwork& net, Seating trainSeats[],
    int maxTrains) {
    //train

    cout << "\n    " << BOLD << CYN << "  TRAINS LOADED: " << RST << endl;
    if (avlRoot == nullptr) {
        cout << "    " << DIM << "  (none) " << RST << endl;
    }
    else {
        cout << "    " << BOLD << CYN
            << "  ID    Name                  Coaches " << RST << endl;
        cout << "    " << DIM << "  ----  --------------------  -------" << RST << endl;
        inorder(avlRoot);
    }

    // coachs
    cout << "\n    " << BOLD << CYN << "  COACHES LOADED: " << RST << endl;
    bool anyCoach = false;
    for (int tid = 1; tid <= maxTrains; tid++) {
        if (trainCoaches[tid].head == nullptr) continue;
        anyCoach = true;
        cout << "    " << BOLD << "  Train " << BCYN << tid << RST << BOLD << ": " << RST;
        Coach* c = trainCoaches[tid].head;
        while (c != nullptr) {
            cout << BCYN << "[" << c->coach_id << "]" << RST;
            if (c->next != nullptr) cout << DIM << " -> " << RST;
            c = c->next;
        }
        cout << endl;
    }
    if (!anyCoach) cout << "    " << DIM << "  (none)" << RST << endl;

    // network
    cout << "\n    " << BOLD << CYN << "  NETWORK ROUTES LOADED: " << RST << endl;
    bool anyRoute = false;
    for (int i = 0; i < RailwayNetwork::size; i++) {
        Route* r = net.routes[i];
        while (r != nullptr) {
            if (i < r->des_index) {
                anyRoute = true;
                cout << "    " << "  " << BCYN << net.cities[i] << RST
                    << DIM << " ↔ " << RST
                    << BCYN << net.cities[r->des_index] << RST
                    << "  " << BCYN << "(" << (int)r->distance << " km)" << RST << endl;
            }
            r = r->next;
        }
    }
    if (!anyRoute) cout << "    " << DIM << "  (none)" << RST << endl;

    // seat
    cout << "\n    " << BOLD << CYN << "  SEATS LOADED: " << RST << endl;
    bool anySeat = false;
    for (int tid = 1; tid <= maxTrains; tid++) {
        // Check if this train has any seats in any hash bucket
        bool hasSeat = false;
        for (int i = 0; i < Seating::size; i++) {
            if (trainSeats[tid].seats[i] != nullptr) { hasSeat = true; break; }
        }
        if (!hasSeat) continue;
        anySeat = true;
        cout << "    " << BOLD << "  Train " << BCYN << tid << RST << BOLD << ":\n" << RST;
        for (int i = 0; i < Seating::size; i++) {
            Seat* s = trainSeats[tid].seats[i];
            while (s != nullptr) {
                cout << "      Seat " << BCYN << s->seat_no << RST << "  →  ";
                if (s->booked) cout << BRED << "BOOKED " << RST << endl;
                else           cout << BGRN << "Available" << RST << endl;
                s = s->next;
            }
        }
    }
    if (!anySeat) cout << "    " << DIM << "  (none)" << RST << endl;


    cout << endl;
}

void menuStorage() {
    int choice;
    do {
        printBanner("MODULE 6 Data Storage", BCYN);

        cout << "    " BOLD CYN "-- Save --" RST << endl;
        menuItem("1", "Save ALL data     (railway_data.txt)");
        menuItem("2", "Save Trains only  (railway_trains.txt)");
        menuItem("3", "Save Coaches only (railway_coaches.txt)");
        menuItem("4", "Save Network only (railway_network.txt)");
        menuItem("5", "Save Seats only   (railway_seats.txt)");

        cout << "" BOLD CYN "-- Load --" RST << endl;
        menuItem("6", "Load ALL data       (railway_data.txt)");
        menuItem("7", "Load Trains only    (railway_trains.txt)");
        menuItem("8", "Load Coaches only   (railway_coaches.txt)");
        menuItem("9", "Load Network only   (railway_network.txt)");
        menuItem("10", "Load Seats only    (railway_seats.txt)");

        menuItem("0", "Back", RED);
        choice = inputNumber("  Choice: ");
        cout << endl;

        switch (choice) {
        case 1: save_all(root, trainCoaches, network, trainSeats, MAX_TRAINS);   break;
        case 2: save_trains(root);                                                break;
        case 3: save_coaches(trainCoaches, MAX_TRAINS);                          break;
        case 4: save_network(network);                                            break;
        case 5: save_seats(trainSeats, MAX_TRAINS);                              break;

        case 6:
            load_all(root, trainCoaches, network, trainSeats, MAX_TRAINS);
            INFO("Full data loaded. Here's what was restored:");
            printLoadedSummary(root, trainCoaches, network, trainSeats, MAX_TRAINS);
            break;

        case 7:
            load_trains(root);
            INFO("Trains loaded. Here's what was restored:");
            printLoadedSummary(root, trainCoaches, network, trainSeats, MAX_TRAINS);
            break;

        case 8:
            load_coaches(trainCoaches, MAX_TRAINS);
            INFO("Coaches loaded. Here's what was restored:");
            printLoadedSummary(root, trainCoaches, network, trainSeats, MAX_TRAINS);
            break;

        case 9:
            load_network(network);
            INFO("Network loaded. Here's what was restored:");
            printLoadedSummary(root, trainCoaches, network, trainSeats, MAX_TRAINS);
            break;

        case 10:
            load_seats(trainSeats, MAX_TRAINS);
            INFO("Seats loaded. Here's what was restored:");
            printLoadedSummary(root, trainCoaches, network, trainSeats, MAX_TRAINS);
            break;

        case 0: break;
        default: ERR("Invalid choice.");
        }

    } while (choice != 0);
}


//main


void mainMenu() {
    int choice;
    do {

        menuItem("1", string("Train Registry      ") + DIM);
        menuItem("2", string("Coach Management    ") + DIM);
        menuItem("3", string("Railway Network     ") + DIM);
        menuItem("4", string("Seat Management     ") + DIM);
        menuItem("5", string("Operation Logger    ") + DIM);
        menuItem("6", string("Save / Load Data    ") + DIM);
        menuItem("0", "Exit", RED);
        choice = inputNumber("  Choice: ");
        cout << endl;

        switch (choice) {
        case 1: menuTrains();  break;
        case 2: menuCoaches(); break;
        case 3: menuNetwork(); break;
        case 4: menuSeating(); break;
        case 5: menuLogger();  break;
        case 6: menuStorage(); break;
        case 0: break;
        default: ERR("Invalid choice. Try again.");
        }

    } while (choice != 0);
}

int main() {
    initCities();

    cout << "" CYN BOLD
        << "  ========================================" << endl
        << "  |    RAILWAY MANAGEMENT SYSTEM         |" << endl
        << "  ========================================" << endl
        << RST << endl;

    mainMenu();

    cout << "" BCYN "Save all data before exiting? (y/n): " RST << endl;
    char ans; cin >> ans;
    if (ans == 'y' || ans == 'Y') {
        save_all(root, trainCoaches, network, trainSeats, MAX_TRAINS);
        cout << "" BGRN "Data saved. " RST DIM "Goodbye!" RST << endl;
    }
    else {
        cout << "" DIM "Exiting without saving. Goodbye!" RST << endl;
    }

    return 0;
}