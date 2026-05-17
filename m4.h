#include<iostream>
#include<string>
using namespace std;

struct Seat {
	int seat_no;
	bool booked;
	Seat* next;

	Seat(int s) {
		seat_no = s;
		booked = false;
		next = nullptr;
	}
};

struct SeatNode {
	int seat_no;
	bool booked;
	SeatNode* left;
	SeatNode* right;

	SeatNode(int s) {
		seat_no = s;
		booked = false;
		left = nullptr;
		right = nullptr;
	}
};

class Seating {
public:
	static const int size = 100;
	Seat* seats[size];
	SeatNode* root;

	Seating() {
		for (int i = 0; i < size; i++) {
			seats[i] = nullptr;
		}
		root = nullptr;
	}

	bool is_duplicate(int s) {
		for (int i = 0; i < size; i++) {
			Seat* seat = seats[i];
			while (seat != nullptr) {
				if (seat->seat_no == s) {
					return true;
				}
				seat = seat->next;
			}
		}
		return false;
	}

	SeatNode* insert_seat(SeatNode* node, int s) {
		if (node == nullptr) {
			return new SeatNode(s);
		}
		if (s < node->seat_no) {
			node->left = insert_seat(node->left, s);
		}
		else if (s > node->seat_no) {
			node->right = insert_seat(node->right, s);
		}
		return node;
	}

	SeatNode* bst_min(SeatNode* node) {
		while (node->left != nullptr)
			node = node->left;
		return node;
	}

	SeatNode* delete_BST_node(SeatNode* node, int s) {
		if (node == nullptr) return nullptr;

		if (s < node->seat_no) {
			node->left = delete_BST_node(node->left, s);
		}
		else if (s > node->seat_no) {
			node->right = delete_BST_node(node->right, s);
		}
		else {
			// Case 1: leaf node
			if (node->left == nullptr && node->right == nullptr) {
				delete node;
				return nullptr;
			}
			// Case 2a: only right child
			else if (node->left == nullptr) {
				SeatNode* temp = node->right;
				delete node;
				return temp;
			}
			// Case 2b: only left child
			else if (node->right == nullptr) {
				SeatNode* temp = node->left;
				delete node;
				return temp;
			}
			// Case 3: two children 
			else {
				SeatNode* successor = bst_min(node->right);
				node->seat_no = successor->seat_no;
				node->booked = successor->booked;
				node->right = delete_BST_node(node->right, successor->seat_no);
			}
		}
		return node;
	}

	void add_seat(int s) {
		if (is_duplicate(s)) {
			cout << "Seat already added" << endl;
			return;
		}

		int index = s % size;

		Seat* newseat = new Seat(s);
		newseat->next = seats[index];
		seats[index] = newseat;

		root = insert_seat(root, s);
	}

	void add_seat(int s, bool booked_status) {
		if (is_duplicate(s)) {
			cout << "Seat already added" << endl;
			return;
		}

		int index = s % size;

		Seat* newseat = new Seat(s);
		newseat->booked = booked_status;
		newseat->next = seats[index];
		seats[index] = newseat;

		root = insert_seat(root, s);
		SeatNode* bnode = search_BST(root, s);
		if (bnode != nullptr) bnode->booked = booked_status;
	}

	bool delete_seat(int s, bool& was_booked) {
		int index = s % size;
		Seat* temp = seats[index];
		Seat* prev = nullptr;

		while (temp != nullptr) {
			if (temp->seat_no == s) {
				was_booked = temp->booked;

				if (prev == nullptr) {
					seats[index] = temp->next;
				}
				else {
					prev->next = temp->next;
				}
				delete temp;

				root = delete_BST_node(root, s);
				return true;
			}
			prev = temp;
			temp = temp->next;
		}
		return false;   // seat not found
	}

	Seat* search_seat(int s) {
		int index = s % size;
		Seat* temp = seats[index];

		while (temp != nullptr) {
			if (temp->seat_no == s) {
				return temp;
			}
			temp = temp->next;
		}
		return nullptr;
	}

	SeatNode* search_BST(SeatNode* node, int s) {
		if (node == nullptr) return nullptr;
		if (s == node->seat_no) return node;
		if (s < node->seat_no) return search_BST(node->left, s);
		return search_BST(node->right, s);
	}

	void book_seat(int s) {
		Seat* seat = search_seat(s);

		if (seat == nullptr) {
			cout << "Seat not found" << endl;
			return;
		}

		if (seat->booked == true) {
			cout << "Seat already booked" << endl;
		}
		else {
			seat->booked = true;
			SeatNode* bnode = search_BST(root, s);
			if (bnode != nullptr) bnode->booked = true;
		}
	}

	void cancel_seat(int s) {
		Seat* seat = search_seat(s);

		if (seat == nullptr) {
			cout << "Seat not found" << endl;
			return;
		}

		if (seat->booked == false) {
			cout << "Seat isn't booked" << endl;
		}
		else {
			seat->booked = false;
			SeatNode* bnode = search_BST(root, s);
			if (bnode != nullptr) bnode->booked = false;
		}
	}

	void inorder(SeatNode* node) {
		if (node == nullptr) {
			return;
		}

		inorder(node->left);
		cout << node->seat_no << "\t" << (node->booked ? "BOOKED" : "Available") << endl;
		inorder(node->right);
	}

	void display() {
		inorder(root);
		cout << endl;
	}

	void delete_seats() {
		for (int i = 0; i < size; i++) {
			Seat* temp = seats[i];
			while (temp != nullptr) {
				Seat* next = temp->next;
				delete temp;
				temp = next;
			}
			seats[i] = nullptr;
		}
	}

	void delete_BST(SeatNode* node) {
		if (node == nullptr) {
			return;
		}
		delete_BST(node->left);
		delete_BST(node->right);
		delete node;
	}

	~Seating() {
		delete_seats();
		delete_BST(root);
		root = nullptr;
	}

};
