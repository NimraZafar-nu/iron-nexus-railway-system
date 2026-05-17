#include<iostream>
#include<string>
using namespace std;

struct Coach {
	int coach_id;
	Coach* next;
	Coach* prev;

	Coach(int c) {
		coach_id = c;
		next = nullptr;
		prev = nullptr;
	}
};

class Coaches {
public:
	Coach* head;
	Coach* tail;

	Coaches() {
		head = nullptr;
		tail = nullptr;
	}

	~Coaches() {
		Coach* temp = head;
		while (temp != nullptr) {
			head = head->next;
			delete temp;
			temp = head;
		}
		head = nullptr;
		tail = nullptr;
	}

	// Returns number of coaches currently in this list
	int count() const {
		int c = 0;
		Coach* temp = head;
		while (temp != nullptr) {
			c++;
			temp = temp->next;
		}
		return c;
	}

	bool is_duplicate(int id) {
		Coach* temp = head;
		while (temp != nullptr) {
			if (temp->coach_id == id) {
				return true;
			}
			temp = temp->next;
		}
		return false;
	}
	//Add VIP coach
	bool insert_at_front(int id, int max_capacity = -1) {
		if (is_duplicate(id)) {
			cout << "Duplicate id" << endl;
			return false;
		}
		if (max_capacity != -1 && count() >= max_capacity) {
			cout << "Cannot add coach. Train capacity is " << max_capacity
				<< " coaches. Already has " << count() << " coaches." << endl;
			return false;
		}

		Coach* newcoach = new Coach(id);

		if (head == nullptr) {
			head = newcoach;
			tail = newcoach;
		}
		else {
			newcoach->next = head;
			head->prev = newcoach;
			head = newcoach;
		}
		return true;
	}
	//Add Upper Economy Coach
	bool insert_in_middle(int id, int target, int max_capacity = -1) {
		if (is_duplicate(id)) {
			cout << "Duplicate id" << endl;
			return false;
		}
		if (max_capacity != -1 && count() >= max_capacity) {
			cout << "Cannot add coach. Train capacity is " << max_capacity
				<< " coaches. Already has " << count() << " coaches." << endl;
			return false;
		}

		if (head == nullptr) {
			cout << "CoachList is empty" << endl;
			return false;
		}

		Coach* temp = head;
		while (temp != nullptr) {
			if (temp->coach_id == target) {
				Coach* newcoach = new Coach(id);

				newcoach->next = temp->next;
				newcoach->prev = temp;

				if (temp->next != nullptr) {
					temp->next->prev = newcoach;
				}
				else {
					tail = newcoach;
				}

				temp->next = newcoach;
				return true;
			}
			temp = temp->next;
		}
		cout << "Target coach not found" << endl;
		return false;
	}
	//Add Lower Economy Coach
	bool insert_at_end(int id, int max_capacity = -1) {
		if (is_duplicate(id)) {
			cout << "Duplicate id" << endl;
			return false;
		}
		if (max_capacity != -1 && count() >= max_capacity) {
			cout << "Cannot add coach. Train capacity is " << max_capacity
				<< " coaches. Already has " << count() << " coaches." << endl;
			return false;
		}

		Coach* newcoach = new Coach(id);

		if (head == nullptr) {
			head = newcoach;
			tail = newcoach;
			return true;
		}
		tail->next = newcoach;
		newcoach->prev = tail;
		tail = newcoach;
		return true;
	}

	void remove_coach(int target) {
		if (head == nullptr) {
			cout << "Coachlist is empty" << endl;
			return;
		}

		Coach* temp = head;
		while (temp != nullptr) {

			if (temp->coach_id == target) {

				if (head == tail) {
					delete temp;
					head = nullptr;
					tail = nullptr;
					return;
				}

				if (temp == head) {
					head = head->next;
					head->prev = nullptr;
					delete temp;
					return;
				}

				if (temp == tail) {
					tail = tail->prev;
					tail->next = nullptr;
					delete temp;
					return;
				}

				temp->prev->next = temp->next;
				temp->next->prev = temp->prev;
				delete temp;
				return;

			}
			temp = temp->next;
		}
		cout << "Target coach not found" << endl;
	}

	void display_forward() {
		if (head == nullptr) {
			cout << "Coachlist is empty" << endl;
			return;
		}

		Coach* temp = head;
		while (temp != nullptr) {
			cout << temp->coach_id << "\t";
			temp = temp->next;
		}
		cout << endl;
	}

	void display_backward() {
		if (head == nullptr) {
			cout << "Coachlist is empty" << endl;
			return;
		}

		Coach* temp = tail;
		while (temp != nullptr) {
			cout << temp->coach_id << "\t";
			temp = temp->prev;
		}
		cout << endl;
	}

	void reverse() {
		if (head == nullptr) {
			cout << "Coachlist is empty" << endl;
			return;
		}
		if (head->next == nullptr) {
			cout << "Only one coach" << endl;
			return;
		}

		Coach* curr = head;
		Coach* temp = nullptr;

		while (curr != nullptr) {
			temp = curr->prev;
			curr->prev = curr->next;
			curr->next = temp;
			curr = curr->prev;
		}

		temp = head;
		head = tail;
		tail = temp;
	}

};
