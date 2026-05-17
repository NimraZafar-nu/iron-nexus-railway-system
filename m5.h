#ifndef M5_H
#define M5_H

#include <iostream>
#include <string>
#include <ctime>        
using namespace std;

enum ActionType {
    ADD_TRAIN,
    DELETE_TRAIN,
    UPDATE_TRAIN,
    ADD_COACH,
    REMOVE_COACH,
    ADD_ROUTE,
    REMOVE_ROUTE,
    BOOK_SEAT,
    CANCEL_SEAT,
    ADD_SEAT,     
    DELETE_SEAT   
};

inline string actionTypeToString(ActionType t) {
    switch (t) {
    case ADD_TRAIN:    return "ADD_TRAIN";
    case DELETE_TRAIN: return "DELETE_TRAIN";
    case UPDATE_TRAIN: return "UPDATE_TRAIN";
    case ADD_COACH:    return "ADD_COACH";
    case REMOVE_COACH: return "REMOVE_COACH";
    case ADD_ROUTE:    return "ADD_ROUTE";
    case REMOVE_ROUTE: return "REMOVE_ROUTE";
    case BOOK_SEAT:    return "BOOK_SEAT";
    case CANCEL_SEAT:  return "CANCEL_SEAT";
    case ADD_SEAT:     return "ADD_SEAT";
    case DELETE_SEAT:  return "DELETE_SEAT";
    default:           return "UNKNOWN";
    }
}

struct LogEntry {
    ActionType  type;

    int         train_id;      
    string      train_name;    
    int         coach_count;    

    int         coach_id;       
    int         after_coach_id; 

    int         route_start;    
    int         route_end;      
    double      route_distance; 

    int         seat_number;  
    bool        seat_booked;    

    string      old_value;
    string      new_value;

    long long   timestamp;
    int         sequence_id;

    LogEntry() {
        type = ADD_TRAIN;
        train_id = -1;
        train_name = "";
        coach_count = -1;
        coach_id = -1;
        after_coach_id = -1;
        route_start = -1;
        route_end = -1;
        route_distance = 0.0;
        seat_number = -1;
        seat_booked = false;
        old_value = "";
        new_value = "";
        timestamp = (long long)time(nullptr);
        sequence_id = 0;
    }

    void print() const {
        cout << "[#" << sequence_id << "] "
            << actionTypeToString(type);

        if (train_id != -1) cout << "  train=" << train_id;
        if (train_name != "") cout << "(" << train_name << ")";
        if (coach_count != -1) cout << "  coaches=" << coach_count;
        if (coach_id != -1) cout << "  coach=" << coach_id;
        if (route_start != -1) cout << "  route=" << route_start
            << "->" << route_end
            << "(" << route_distance << "km)";
        if (seat_number != -1) {
            cout << "  seat=" << seat_number;
            if (type == ADD_SEAT || type == DELETE_SEAT)
                cout << "(" << (seat_booked ? "booked" : "unbooked") << ")";
        }
        if (old_value != "") cout << "  old=[" << old_value << "]";
        if (new_value != "") cout << "  new=[" << new_value << "]";

        time_t ts = (time_t)timestamp;
        char   buf[32];
#ifdef _WIN32
        struct tm timeinfo;
        localtime_s(&timeinfo, &ts);
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &timeinfo);
#else
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&ts));
#endif
        cout << "  @" << buf << endl;
    }
};

struct StackNode {
    LogEntry   entry;
    StackNode* next;

    StackNode(const LogEntry& e) : entry(e), next(nullptr) {}
};

class Stack {
private:
    StackNode* top_node;
    int        count;

public:
    Stack() : top_node(nullptr), count(0) {}

    ~Stack() {
        clear();
    }

    void push(const LogEntry& entry) {
        StackNode* node = new StackNode(entry);
        node->next = top_node;
        top_node = node;
        count++;
    }

    LogEntry pop() {
        if (isEmpty()) {
            cout << "[Logger] ERROR: pop() called on empty stack." << endl;
            return LogEntry();
        }

        StackNode* temp = top_node;
        LogEntry   entry = temp->entry;
        top_node = top_node->next;
        delete temp;
        count--;
        return entry;
    }

    LogEntry peek() const {
        if (isEmpty()) {
            cout << "[Logger] ERROR: peek() called on empty stack." << endl;
            return LogEntry();
        }
        return top_node->entry;
    }

    bool isEmpty() const {
        return top_node == nullptr;
    }

    int getSize() const {
        return count;
    }

    void clear() {
        while (!isEmpty()) {
            pop();
        }
    }

    void printTop(int limit) const {
        StackNode* curr = top_node;
        int        shown = 0;

        while (curr != nullptr && shown < limit) {
            curr->entry.print();
            curr = curr->next;
            shown++;
        }
    }
};

class OperationLogger {
private:
    Stack     undoStack;
    Stack     redoStack;
    int       sequence_counter;   

public:
    OperationLogger() : sequence_counter(0) {}

    ~OperationLogger() {
        clearLogs();
    }

    void recordAction(LogEntry entry) {
        entry.sequence_id = ++sequence_counter;

        undoStack.push(entry);
        redoStack.clear();

        cout << "[Logger] Recorded: " << actionTypeToString(entry.type);
        if (entry.train_id != -1) cout << "  train=" << entry.train_id;
        if (entry.coach_id != -1) cout << "  coach=" << entry.coach_id;
        if (entry.seat_number != -1) cout << "  seat=" << entry.seat_number;
        cout << endl;
    }

    LogEntry undo() {
        if (undoStack.isEmpty()) {
            cout << "[Logger] Nothing to undo." << endl;
            return LogEntry();
        }

        LogEntry entry = undoStack.pop();
        redoStack.push(entry);

        cout << "[Logger] Undo: " << actionTypeToString(entry.type)
            << "  [#" << entry.sequence_id << "]" << endl;

        return entry;
    }

    LogEntry redo() {
        if (redoStack.isEmpty()) {
            cout << "[Logger] Nothing to redo." << endl;
            return LogEntry();
        }

        LogEntry entry = redoStack.pop();
        undoStack.push(entry);

        cout << "[Logger] Redo: " << actionTypeToString(entry.type)
            << "  [#" << entry.sequence_id << "]" << endl;

        return entry;
    }

    void showRecentActions(int count = 10) const {
        if (undoStack.isEmpty()) {
            cout << "[Logger] No actions recorded yet." << endl;
            return;
        }

        cout << "========== Recent Actions (newest first) ==========" << endl;
        undoStack.printTop(count);
        cout << "====================================================" << endl;
    }

    void clearLogs() {
        undoStack.clear();
        redoStack.clear();
        cout << "[Logger] All logs cleared. (Data unaffected. Counter continues from "
            << sequence_counter << ".)" << endl;
    }

    int undoSize() const { return undoStack.getSize(); }
    int redoSize() const { return redoStack.getSize(); }

    bool canUndo() const { return !undoStack.isEmpty(); }
    bool canRedo() const { return !redoStack.isEmpty(); }
};


inline OperationLogger& getLogger() {
    static OperationLogger instance;
    return instance;
}

#define logger (getLogger())

#endif 