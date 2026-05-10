#include<iostream>
#include<string>
using namespace std;

#define Max 50

struct Customer {
    int id;
    string name;
    int No_tickets;
};

class Queue {
public:
    Customer array[Max];
    int front, rear;

    Queue() {
        front = -1;
        rear = -1;
    }

    bool isEmpty() {
        return (front == -1);
    }

    bool isFull() {
        return ((rear + 1) % Max == front);
    }
  // For adding customers in queue
    void enqueue(Customer c) {
        if (isFull()) {
            cout << "Queue is Full! Cannot add customer." << endl;
            return;
        }

        if (isEmpty()) {
            front = rear = 0;
        } else {
            rear = (rear + 1) % Max;
        }

        array[rear] = c;
        cout << "Customer added to queue." << endl;
    }
   // For removing customers from queue
    Customer dequeue() {
        Customer temp;

        if (isEmpty()) {
            cout << "Queue is empty! No customer to serve" << endl;
            return Customer{-1, "NULL", 0};
        }

        temp = array[front];
        cout << "Customer served:" << endl;
        cout << "ID: " << temp.id << endl;
        cout << "Name: " << temp.name << endl;
        cout << "Tickets: " << temp.No_tickets << endl;

        if (front == rear) {
            front = rear = -1;
        } else {
            front = (front + 1) % Max;
        }
        return temp;
    }
    // Displaying data of customers
    void display(){
    
     if (isEmpty()) {
            cout << "Queue is empty! No customer to display" << endl;
            return;
        }
    int i = front;
    while (true) {
    cout << "ID: " << array[i].id
         << " Name: " << array[i].name
         << " Tickets: " << array[i].No_tickets << endl;
    if (i == rear){
	 break;
    }

    i = (i + 1) % Max;
}
    	
	}
};
struct Node{
	Customer data;
	Node* left;
	Node*right;
	Node(Customer c){
	    data =c;
		left=right=NULL;
	}
};
class BST {
public:
    Node* root;

    BST() {
        root = NULL;
    }

    Node* insert(Node* root, Customer c) {
        if (root == NULL) {
            return new Node(c);
        }

        if (c.id < root->data.id) {
            root->left = insert(root->left, c);
        }
        else if (c.id > root->data.id) {
            root->right = insert(root->right, c);
        }
		else {
           cout << "Duplicate ID not allowed" << endl;
			return root;
         }

        return root;
    }
    // Binary search
    bool search(Node* root, int key) {
        if (root == NULL)
            return false;

        if (root->data.id == key)
            return true;

        if (key < root->data.id)
            return search(root->left, key);

        return search(root->right, key);
    }
    // Traversals:
    void inorder(Node* root) {
        if (root == NULL)
            return;

        inorder(root->left);
        cout << root->data.id << " -> ";
        inorder(root->right);
    }
    void preorder(Node* root) {
        if (root == NULL)
            return;

        cout << root->data.id << " -> ";
        preorder(root->left);
        preorder(root->right);
    }
     void postorder(Node* root) {
        if (root == NULL)
            return;

        postorder(root->left);
        postorder(root->right);
        cout << root->data.id << " -> ";
    }
};
   // Sorting Algorithm
void BubbleSort(Customer array[], int n){
	for(int i=0;i<n-1;i++){
		for(int j=0;j<n-i-1;j++){
			if(array[j].id>array[j+1].id){
				Customer temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
			}
		}
	}
}
int main() {

    Queue q;
    BST b;

    Customer c;
    int choice;
        
    // Menu :
    do {
        cout << "Ticket Counter System"<<endl;
        cout << "1. Add Customer"<<endl;
        cout << "2. Serve Customer "<<endl;
        cout << "3. Display Queue"<<endl;
        cout << "4. Search Customer "<<endl;
        cout << "5. BST Traversal"<<endl;
        cout << "6. Sort Customers by id "<<endl;
        cout << "7. Exit"<<endl;

        cout << "Enter choice: ";
        cin >> choice;
    switch(choice){
    	case 1 :
    		cout<<"Enter name of customer " << endl;
    		cin>>c.name;
    		cout<<"Enter id of customer "<< endl;
    		cin>>c.id;
    		cout<<"Enter no of tickets "<< endl;
    		cin>>c.No_tickets;
			if (b.search(b.root, c.id)) {
            cout << "Duplicate ID not allowed!" << endl;
            break;
             }
    		q.enqueue(c);
    		b.root=b.insert(b.root,c);
    		break;
    	case 2 :
    		q.dequeue();
    		break;
    	case 3 :
    		q.display();
    		break;
    	case 4:{
    		int key;
    		cout<<"Enter id to search : " << endl;
    		cin>>key;
    		if(b.search(b.root,key)){
    			cout<< "Person Found " << endl;
    	}
    		else{
    			cout<<"Person Not Found"<< endl;
			}
		    break;
     	}
		case 5 :{
			int order;
			cout<<"Enter order you want to see :"<<endl;     // 1.inorder , 2. preorder 3. postorder
            cin >> order;

            if (order == 1)
                b.inorder(b.root);
            else if (order == 2)
                b.preorder(b.root);
            else if (order == 3)
                b.postorder(b.root);

            cout << endl;
            break;
        }
        case 6:
        	{
        	if (q.isEmpty()) {
            cout << "Queue is empty"<< endl;
            break;
            }
            Customer array[Max];
            int n=0;
            int i = q.front;
            while (true) {
            array[n++] = q.array[i];
            if (i == q.rear){
            break;
             }
             i = (i + 1) % Max;
               }
            BubbleSort(array, n);

           for (int i = 0; i < n; i++) {
            cout << array[i].id << " "
            << array[i].name << " "
            << array[i].No_tickets << endl;
           }
		    break;
	      }
		case 7:
			cout<<"Existing the System."<<endl;
			break;
		default:
			cout<<"Enter Valid Choice " << endl;
    }
}while(choice!=7);
    return 0;
}
