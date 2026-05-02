#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 500
#define CAPACITIY 100
char str[MAX][MAX];

typedef struct AVLnode *AVLNode;
struct AVLnode
{
    char  Element[100];
    int frequency;
    AVLNode Left;
    AVLNode Right;
    int Height; //Balance information
};

typedef struct Hash {
char name [100];
struct Hash*next ;
int frec;
}Hash ;
Hash * head[CAPACITIY];
//aya abdullah id:1220782  section:2
// array of pointer of hash typede
/////////////////////////////////////////
AVLNode Find( char* X, AVLNode T );
AVLNode FindMin( AVLNode T );
AVLNode FindMax( AVLNode T );
int Height( AVLNode P );
int  Max(int Lhs, int Rhs) ;
AVLNode SingleRotateWithLeft( AVLNode K2 );
AVLNode SingleRotateWithRight( AVLNode K1 );
AVLNode DoubleRotateWithLeft( AVLNode K3 );
AVLNode DoubleRotateWithRight( AVLNode K1 );
AVLNode Insert(char *X, AVLNode T);
int Balance(AVLNode root);
void PrintInOrder(AVLNode t);
AVLNode deleteNode(AVLNode T, char *X) ;
AVLNode CreateAVL(AVLNode tree);
void readFromFile( char* filename);
void IsAlpha(char* str);
char* ToUpper(char t[]);
void InorderTraversal(AVLNode tree);
int index (char * x);
void insertHash(char*name,int frec);
void DeleteHash(char* name);
void search (char*x);
void repeated (int frec);
int  uniqueNumber ();
AVLNode MakeEmpty(AVLNode T);
void MostFrequent();

//////////////////////////////////////


int main() {

AVLNode tree= NULL;
char str[100];
int Option ;
 do
    {
        printMenu();
        scanf("%d", &Option) ;

        switch(Option)
        {
        case 1 :
           readFromFile("input.txt");

            break;
        case 2 :
            tree=CreateAVL(tree);
            break;

      case 3:
      printf("please enter the word to add it to AVL:");
        scanf("%s",str);
      tree= Insert(ToUpper(str),tree);

    break;
        case 4 :  printf("Enter word to delete \n ");
          scanf("%s",str);
          tree=deleteNode(tree,ToUpper(str));
            break;
       case 5: PrintInOrder(tree);
       break;
        case 6:

          InorderTraversal(tree);
            break;
        case 7: printf("Enter word to add,please take careful when you enter word ");
            int frec ;
             char str[100];
            scanf("%s",str);
           insertHash(ToUpper(str),frec);
            break;
        case 8:printf("Enter word to delete:");
            char sr[100];
            scanf("%s",sr);
            DeleteHash(ToUpper(sr));
            break;

        case 9: printf("Enter word to search");
          char s[100];
        scanf("%s",s);
         search(s);
            break;
        case 10:
        MostFrequent();
        printf("\n----------------------------\n");
         printf("the number of unique :%d", uniqueNumber());
          int num;
           printf("\n----------------------------\n");
             printf("enter number : ");
             scanf("%d",&num);

          repeated(num);
          break;
            case 11:  printf(" Exist\n");
        break;
        default:
           printf("try again\n");
           break;
        }
    }
    while(Option != 11);




    return 0;
}
//////////////////////////////
void printMenu() //function to print menu
{
    printf(" Menu of my application\n");
    printf("\n\n please select an operation from (1-11).\n\n");
    printf(" 1-Load data from the file\n");
    printf(" 2-Create the AVL tree\n");
    printf(" 3-Insert a word to the AVL tree.\n");
    printf(" 4-Delete a word from the AVL tree.\n");
    printf(" 5-Print the words as sorted in the AVL tree");
    printf(" 6-Create the Hash Table.\n");
    printf(" 7- Insert a word to the Hash table.\n");
    printf(" 8-Delete a word from the hash table.\n");
    printf(" 9-Search for a word in the hash table and print its frequency.\n");
    printf(" 10-Print words statistics.\n");
    printf(" 11-Exit\n");

}
////////////////////////////////////////
///functions of AVL tree
AVLNode Find( char* X, AVLNode T )
{
    if( T == NULL )
        return NULL;
    if( strcmp(X,T->Element )<0)
        return Find( X, T->Left );
    else if(strcmp(X,T->Element )>0)
        return Find( X, T->Right );
    else
        return T;
}

AVLNode FindMin( AVLNode T )
{
    if( T == NULL )
        return NULL;
    else if( T->Left == NULL )
        return T;
    else
        return FindMin( T->Left );
}

AVLNode FindMax( AVLNode T )
{
    if( T != NULL )
        while( T->Right != NULL )
            T = T->Right;

    return T;
}

int Height( AVLNode P )
{
    if( P == NULL )
        return -1;
    else
        return P->Height;
}


int  Max(int Lhs, int Rhs) {
    return (Lhs >Rhs)   ? Lhs : Rhs;
}

AVLNode SingleRotateWithLeft( AVLNode K2 )
{
    AVLNode  K1;

    K1 = K2->Left;
    K2->Left = K1->Right;
    K1->Right = K2;

    K2->Height = Max( Height( K2->Left ), Height( K2->Right )) + 1;
    K1->Height = Max( Height( K1->Left ), K2->Height ) + 1;

    return K1;  /* New root */
}


/* This function can be called only if K1 has a right child */
/* Perform a rotate between a node (K1) and its right child */
/* Update heights, then return new root */

AVLNode SingleRotateWithRight( AVLNode K1 )
{
    AVLNode K2;

    K2 = K1->Right;
    K1->Right = K2->Left;
    K2->Left = K1;

    K1->Height = Max( Height( K1->Left ), Height( K1->Right ) ) + 1;
    K2->Height = Max( Height( K2->Right ), K1->Height ) + 1;

    return K2;  /* New root */
}

/* START: fig4_41.txt */
/* This function can be called only if K3 has a left */
/* child and K3's left child has a right child */
/* Do the left-right double rotation */
/* Update heights, then return new root */

AVLNode DoubleRotateWithLeft( AVLNode K3 )
{
    /* Rotate between K1 and K2 */
    K3->Left = SingleRotateWithRight( K3->Left );

    /* Rotate between K3 and K2 */
    return SingleRotateWithLeft( K3 );
}
/* END */

/* This function can be called only if K1 has a right */
/* child and K1's right child has a left child */
/* Do the right-left double rotation */
/* Update heights, then return new root */

AVLNode DoubleRotateWithRight( AVLNode K1 )
{
    /* Rotate between K3 and K2 */
    K1->Right = SingleRotateWithLeft( K1->Right );

    /* Rotate between K1 and K2 */
    return SingleRotateWithRight( K1 );
}

AVLNode Insert(char *X, AVLNode T) {
    if (T == NULL) {
        /* Create and return a one-node tree */
        T = (AVLNode*)malloc(sizeof(struct AVLnode));
        if (T == NULL) {
            printf("Out of space!!!");
            return NULL;
        } else {
            T->frequency=1;
            strcpy(T->Element, X);
            T->Height = 0;
            T->Left = T->Right = NULL;
        }
    } else if (strcmp(X, T->Element) < 0) {
        T->Left = Insert(X, T->Left);
        if (Height(T->Left) - Height(T->Right) == 2) {
            if (strcmp(X, T->Left->Element) < 0)
                T = SingleRotateWithLeft(T);
            else
                T = DoubleRotateWithLeft(T);
        }
    } else if (strcmp(X, T->Element) > 0) {
        T->Right = Insert(X, T->Right);
        if (Height(T->Right) - Height(T->Left) == 2) {
            if (strcmp(X, T->Right->Element) > 0)
                T = SingleRotateWithRight(T);
            else
                T = DoubleRotateWithRight(T);
        }
    }
    else {//if it exists
        T->frequency++;
    }
    T->Height = Max(Height(T->Left), Height(T->Right)) + 1;

    return T;
}

int Balance(AVLNode root) {// to check if it is balance or not
    if (root == NULL)//the tree is empty
        return 0;
    else
        return Height(root->Left) - Height(root->Right);
}

void PrintInOrder(AVLNode t) {// left root right
    if (t != NULL) {
        PrintInOrder(t->Left);
        printf("Word:%s\t", t->Element);
        printf("frequency:%d\t", t->frequency);
        printf("%\n");


        PrintInOrder(t->Right);
    }
}

AVLNode deleteNode(AVLNode T, char *X) {
    if (T == NULL)
        return NULL;
    if (strcmp(X, T->Element) < 0)
        T->Left = deleteNode(T->Left, X);
    else if (strcmp(X, T->Element) > 0)
        T->Right = deleteNode(T->Right, X);
    else {
        if (T->Left == NULL && T->Right == NULL) {// has no child
            free(T);
        return NULL;

        } else if (T->Left == NULL) {
            AVLNode temp = T->Right;
            free(T);
            return temp;
        } else if (T->Right == NULL) {
            AVLNode temp = T->Left;
            free(T);
            return temp;
        } else {
            AVLNode temp = FindMin(T->Right);
            strcpy(T->Element, temp->Element);
            T->frequency=temp->frequency;
            T->Right = deleteNode(T->Right,temp->Element);
        }
    }

//update height
    T->Height = Max(Height(T->Left), Height(T->Right)) + 1;

    int bal = Balance(T);
// check balance of tree
    if (bal > 1) {
        if (Balance(T->Left) >= 0)
            T = SingleRotateWithLeft(T);
        else
            T = DoubleRotateWithLeft(T);
    } else if (bal < -1) {
        if (Balance(T->Right) <= 0)
            T = SingleRotateWithRight(T);
        else
            T = DoubleRotateWithRight(T);
    }


    return T;
}
/////////////////////////////////
AVLNode CreateAVL(AVLNode tree){// copy data from file(save in array of string) to AVL tree
for (int j = 0; j < MAX; j++) {
        int i=0;
        char*newword;
// printf("%s",str[j]);
 char *t=strtok(str[j]," ");
while (t!=NULL) {


   char*x=ToUpper(t);
tree=Insert(x,tree);
t = strtok(NULL," ");


        }}
        printf("\nits done\n");
return tree;
}
/////////////////////////////////////////
void readFromFile( char* filename) {
    if (filename == NULL) {
        printf("Error: filename is NULL\n");
        return;
    }

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file\n");
        return;
}

    char line[MAX];
    //char str[MAX][MAX];
    int i=0;
    while (fgets(line,sizeof(line),file)!=NULL) {
        IsAlpha(line);
      strcpy(str[i], line);
        i++;
    }

    printf("Reading done.\n");
    fclose(file);
}
////////////////////////////////////////
void IsAlpha(char* str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (!isalpha(str[i])) {
            str[i] = ' '; // replace non alphabetic characters with space
        }
    }
}
char* ToUpper(char t[]) {// change word to upper case
    for (int i = 0; t[i] != '\0'; i++) {
        t[i] = toupper(t[i]);
    }
    return t;
}
///////////////////////////////////////////
void InorderTraversal(AVLNode tree) {// copy data from AVL tree to Hash table
    if (tree != NULL) {
        InorderTraversal(tree->Left);
        insertHash(tree->Element,tree->frequency);
        InorderTraversal(tree->Right);
    }
}

int index (char * x){// find index to store node in it
int length=strlen (x);
int hashValue=0;
for (int i=0; i<length;i++){
   hashValue+=x[i];

}
return (hashValue%CAPACITIY);
}
void insertHash(char*name,int frec){

    int i=index(name);
Hash*newnode;

    newnode=(Hash*)malloc (sizeof(Hash));
strcpy(newnode->name,name);
if (frec==0){
   frec=1;
}
newnode->frec=frec;
newnode->next=NULL;

if(head[i]==NULL)
    head[i]=newnode;

else{
    Hash*temp=head[i];
    while(temp->next!=NULL){
        if (strcmp(temp->name,name)==0){
            temp->frec+=1;
            printf("table[%d]:%s frec:%d\n",i,temp->name,temp->frec);
            break;
        }
        temp=temp->next;
    }
    if (strcmp(temp->name,name)==0){// if it already exist in hash
        ++temp->frec;
       printf("table[%d]:%s frec:%d\n",i,temp->name,temp->frec);
        return;
    }
    temp->next=newnode;
}
printf("table[%d]:%s frec:%d\n",i,head[i]->name,head[i]->frec);

}

void DeleteHash(char* name) {
  int i = index(name);

    if (head[i] == NULL) {
        printf("Element doesnt exist\n");
        return;
    }

    Hash* current = head[i];
    Hash* prev = NULL;

    while (current != NULL && strcmp(current->name, name) != 0) {
        prev = current;
        current = current->next;
    }

    if (current == NULL) {
        printf("Element doesnt exist\n");
        return;
    }

    // If frequency is 1, delete the node
    if (current->frec == 1) {
        if (prev == NULL) {
            head[i] = current->next;
        } else {
            prev->next = current->next;
        }
        free(current);
    } else { // If frequency is greater than 1, decrement the frequency
        --current->frec;
    }
}



void  search (char*x){
int i=index(x);
if(head[i]==NULL){
   printf("it does not  exsit\n");
}
else {
    Hash*c=head[i];
    while (c!=NULL){
       if(strcmp(c->name,x)==0) {
  printf("\nfrequency:%d\n",c->frec);
        break;
       }
   c=c->next; }
        if(c==NULL)
         printf("it does not  exsit\n");
}


}
void repeated (int frec){

    for(int j=0;j<CAPACITIY;j++){

if(head[j]==NULL){
   continue;
}
else {
    Hash*c=head[j];
    while (c!=NULL){
       if(c->frec==frec){
       printf("\nword:%s frecuncy:%d\n",c->name,c->frec);
       }
   c=c->next; }

}}


}
int  uniqueNumber (){
    int count=0;
    for(int j=0;j<CAPACITIY;j++){

if(head[j]==NULL){
   continue;
}
else {
    Hash*c=head[j];
    while (c!=NULL){
       if(c->frec==1){
        count++;
       }
   c=c->next; }

}}
return count;

}
AVLNode MakeEmpty(AVLNode T)
{
    if (T == NULL)
    {
        return NULL;
    }
    else
    {
        MakeEmpty(T->Left);
        MakeEmpty(T->Right);
        free(T);
    }

    return NULL;
}
 void MostFrequent  (){
    int Max=1;
    Hash*temp;
    for(int j=0;j<CAPACITIY;j++){

if(head[j]==NULL){
   continue;
}
else {
    Hash*c=head[j];

    while (c!=NULL){
       if(c->frec>Max){
       Max=c->frec;
       temp=c;
    printf("the Most frequent:%s frequency:%d\n",temp->name,temp->frec);
       }
   c=c->next; }

}}


}
