#include<iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};

struct LinkedList {
    Node* head;
    int size;
    
    LinkedList() : head(nullptr), size(0) {}
    
    void initialize() {
        int n;
        scanf("%d", &n);
        int *a = new int[n];
        for(int i = 0; i < n; i++) scanf("%d", &a[i]);
        
        if (n > 0) {
            head = new Node(a[0]);
            Node* current = head;
            for(int i = 1; i < n; i++) {
                current->next = new Node(a[i]);
                current = current->next;
            }
            size = n;
        }
        
        delete[] a;
    }

    void insert(int i, int x) {
        if (i == 0) {
            Node* newNode = new Node(x);
            newNode->next = head;
            head = newNode;
            size++;
            return;
        }
        
        Node* current = head;
        for(int j = 1; j < i && current != nullptr; j++) {
            current = current->next;
        }
        
        if (current != nullptr) {
            Node* newNode = new Node(x);
            newNode->next = current->next;
            current->next = newNode;
            size++;
        }
    }

    void erase(int i) {
        if (i == 1 && head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
            size--;
            return;
        }
        
        Node* current = head;
        for(int j = 1; j < i - 1 && current != nullptr; j++) {
            current = current->next;
        }
        
        if (current != nullptr && current->next != nullptr) {
            Node* temp = current->next;
            current->next = temp->next;
            delete temp;
            size--;
        }
    }

    void swap() {
        if (head == nullptr || head->next == nullptr) return;
        
        Node* prev = nullptr;
        Node* current = head;
        head = head->next;
        
        while (current != nullptr && current->next != nullptr) {
            Node* first = current;
            Node* second = current->next;
            Node* nextPair = second->next;
            
            second->next = first;
            first->next = nextPair;
            
            if (prev != nullptr) {
                prev->next = second;
            }
            
            prev = first;
            current = nextPair;
        }
    }

    void moveback(int i, int x) {
        if (i == 0 || x == 0 || head == nullptr) return;
        
        Node* firstPart = head;
        Node* current = head;
        
        for(int j = 1; j < i && current != nullptr; j++) {
            current = current->next;
        }
        
        if (current == nullptr) return;
        
        Node* endOfFirstPart = current;
        Node* secondPartStart = current->next;
        
        if (secondPartStart == nullptr) return;
        
        current = secondPartStart;
        for(int j = 1; j < x && current != nullptr; j++) {
            current = current->next;
        }
        
        if (current == nullptr) return;
        
        Node* insertAfter = current;
        Node* remaining = insertAfter->next;
        
        head = secondPartStart;
        endOfFirstPart->next = remaining;
        insertAfter->next = firstPart;
    }

    int query(int i) {
        Node* current = head;
        for(int j = 1; j < i && current != nullptr; j++) {
            current = current->next;
        }
        return (current != nullptr) ? current->data : 0;
    }

    void printAll() {
        Node* current = head;
        bool first = true;
        while (current != nullptr) {
            if (!first) printf(" ");
            printf("%d", current->data);
            first = false;
            current = current->next;
        }
        printf("\n");
    }

    void ClearMemory() {
        Node* current = head;
        while (current != nullptr) {
            Node* temp = current;
            current = current->next;
            delete temp;
        }
        head = nullptr;
        size = 0;
    }
};

int main() {
    LinkedList List;
    int m, op, i, x;
    List.initialize();
    scanf("%d", &m);
    while(m--) {
        scanf("%d", &op);
        if(op == 1) {
            scanf("%d%d", &i, &x);
            List.insert(i, x);
        }
        else if(op == 2) {
            scanf("%d", &i);
            List.erase(i);
        }
        else if(op == 3) {
            List.swap();
        }
        else if(op == 4) {
            scanf("%d%d",&i, &x);
            List.moveback(i, x);
        }
        else if(op == 5) {
            scanf("%d", &i);
            printf("%d\n", List.query(i));
        }
        else if(op == 6) {
            List.printAll();
        }
    }
    List.ClearMemory();
    return 0;
}
