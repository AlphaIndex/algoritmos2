#include <cassert>
#include <string>
#include <iostream>
#include <limits>
using namespace std;

int main(){
    AVL* avl = new AVL();
    avl->insertar(6);
    avl->insertar(5);
    avl->insertar(4);
    avl->insertar(3);
    avl->insertar(2);
    avl->insertar(50);
    avl->insertar(-4);
    avl->insertar(89);
    avl->inOrder();
    delete avl;
}