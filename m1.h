#include<iostream>
#include<string>
using namespace std;

struct Train {
	int id = 0;   
	string name;
	int coach_count = 0;
};

int active_train = 0;

struct Node {
	Train data;
	Node* left;
	Node* right;
	int height;
	Node(int id, string name, int coaches) {
		data.id = id;
		data.name = name;
		data.coach_count = coaches;
		left = right = NULL;
		height = 1;
	}
};

Node* root = NULL;

// Forward declarations
int   get_balance(Node* node);
Node* rightRotate(Node* y);
Node* leftRotate(Node* x);

int get_height(Node* node) {
	return (node == NULL) ? 0 : node->height;
}

int max(int n1, int n2) {
	return (n1 > n2) ? n1 : n2;
}

bool is_dup(Node* node, int id) {
	if (node == NULL)          
		return false;
	if (id == node->data.id)
		return true;
	if (id < node->data.id)
		return is_dup(node->left, id);
	else
		return is_dup(node->right, id);
}

// AVL rotations
int get_balance(Node* node) {
	if (node == NULL) return 0;
	return get_height(node->left) - get_height(node->right);
}

Node* rightRotate(Node* y) {
	Node* x = y->left;
	Node* z = x->right;
	x->right = y;
	y->left = z;
	y->height = max(get_height(y->left), get_height(y->right)) + 1;
	x->height = max(get_height(x->left), get_height(x->right)) + 1;
	return x;
}

Node* leftRotate(Node* x) {
	Node* y = x->right;
	Node* z = y->left;
	y->left = x;
	x->right = z;
	x->height = max(get_height(x->left), get_height(x->right)) + 1;
	y->height = max(get_height(y->left), get_height(y->right)) + 1;
	return y;
}

Node* insert_train(Node* node, int id, string name, int coaches) {
	if (node == NULL) {
		active_train++;
		return new Node(id, name, coaches);
	}
	if (id < node->data.id)
		node->left = insert_train(node->left, id, name, coaches);
	else if (id > node->data.id)
		node->right = insert_train(node->right, id, name, coaches);
	else
		return node;   

	node->height = 1 + max(get_height(node->left), get_height(node->right));

	int balance = get_balance(node);

	// LL
	if (balance > 1 && id < node->left->data.id)
		return rightRotate(node);
	// RR
	if (balance < -1 && id > node->right->data.id)
		return leftRotate(node);
	// LR
	if (balance > 1 && id > node->left->data.id) {
		node->left = leftRotate(node->left);
		return rightRotate(node);
	}
	// RL
	if (balance < -1 && id < node->right->data.id) {
		node->right = rightRotate(node->right);
		return leftRotate(node);
	}

	return node;
}


Node* min_val(Node* node) {
	Node* temp = node;
	while (temp->left != NULL)
		temp = temp->left;
	return temp;
}

Node* del_train(Node* node, int id) {
	if (node == NULL) return NULL;   

	if (id < node->data.id)
		node->left = del_train(node->left, id);
	else if (id > node->data.id)
		node->right = del_train(node->right, id);
	else {
		active_train--;

		if (node->left == NULL && node->right == NULL) {
			delete node;
			return NULL;
		}
		else if (node->left == NULL) {
			Node* temp = node->right;
			delete node;
			return temp;
		}
		else if (node->right == NULL) {
			Node* temp = node->left;
			delete node;
			return temp;
		}
		else {
			
			Node* temp = min_val(node->right);
			node->data = temp->data;
			active_train++;
			node->right = del_train(node->right, temp->data.id);
		}
	}

	node->height = 1 + max(get_height(node->left), get_height(node->right));
	return node;
}

Node* findTrain(Node* node, int id) {
	if (node == NULL) return NULL;   
	if (id == node->data.id) return node;
	if (id < node->data.id) return findTrain(node->left, id);
	else                      return findTrain(node->right, id);
}

void inorder(Node* node) {
	if (node != NULL) {
		inorder(node->left);
		cout << node->data.id << "  " << node->data.name
			<< "  (coaches: " << node->data.coach_count << ")" << endl;
		inorder(node->right);
	}
}

void preorder(Node* node) {
	if (node != NULL) {
		cout << node->data.id << "  " << node->data.name << endl;
		preorder(node->left);
		preorder(node->right);
	}
}

void postorder(Node* node) {
	if (node != NULL) {
		postorder(node->left);
		postorder(node->right);
		cout << node->data.id << "  " << node->data.name << endl;
	}
}