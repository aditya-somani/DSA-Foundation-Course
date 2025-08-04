/*
Practice of queues 

#include<iostream>
using namespace std;
class node{
public : 
    int val;
    node* next;
    node(int data){
        val=data;
        next=NULL;
    }
};

class queues{
    node* head;
    node* tail;
    int size;
public:
    queues(){
        this->head=NULL;
        this->tail=NULL;
        this->size=0;
    }

    void enqueue(int data){  // insert at tail
        node* newNode=new node(data);
        if (this->head==NULL)
        {
            //LL is empty
            this->head=this->tail=newNode;
        }
        else{
            this->tail->next=newNode;
            this->tail=newNode;
        }
        size++;
    }

    void dequeue(){  //delete at head 
        if (this->head==NULL)
        {
            return;
        }
        else{
            node* oldHead=this->head;
            node* newHead=this->head->next;
            this->head=newHead;
            //what if only one node is left?
            if (this->head==NULL)
            {
                this->tail=NULL;
            }
            oldHead->next=NULL;
            delete oldHead;
            size--;
        }
    }

    int getsize(){
        return this->size;
    }

    bool isEmpty(){
        return this->head==NULL;
    }

    int isFront(){
        if (this->head==NULL)
        {
            return -1;
        }
        return this->head->val;
        
    }
};
int main(){
    queues qu;
    qu.enqueue(10);
    qu.enqueue(20);
    qu.enqueue(30);
    qu.dequeue();
    while (not qu.isEmpty())
    {
        cout<<qu.isFront()<<" ";  //20 30
        qu.dequeue();
    }
    return 0;
}

-Now lets practise queues using arrays




*/
#include<iostream>
#include<vector>
using namespace std;

class queues{
    int front;
    int back;
    vector<int> v;
public:
    queues(){
        front=-1;
        back=-1;
    }

    void enqueue(int data){  //insert at tail
        this->v.push_back(data);
        this->back++;
        //When inserting first time
        if (this->back==0)
        {
            this->front=0;
        }
        
    }

    void dequeue(){  //delete at head
        if (this->front==this->back)
        {
            this->back=-1;
            this->front=-1;
            this->v.clear();
        }
        else{
            this->front++;
        }
    }

    int getFront(){
        if (this->front==-1)
        {
            return -1;
        }
        return this->v[this->front];
    }

    bool isEmpty(){
        return this->front==-1;
    }
};

int main(){
    queues qu;
    qu.enqueue(10);
    qu.enqueue(20);
    qu.enqueue(30);
    qu.dequeue();
    while (not qu.isEmpty())
    {
        cout<<qu.getFront()<<" ";  //20 30
        qu.dequeue();
    }
    return 0;
}










