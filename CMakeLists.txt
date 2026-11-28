cmake_minimum_required(VERSION 4.2)
project(ed2_avl_tree_cpp)

set(CMAKE_CXX_STANDARD 20)

#add_executable(ed2_avl_tree_cpp main.cpp
#        include/AVLTree.h
#        src/AVLTreeTest.cpp)

include_directories(include)

add_executable(AVLTreeTest
        src/AVLTreeTest.cpp
        include/Tree.h
        include/AVLTree.h
        include/Queue.h
        include/LinkedQueue.h
)
# Se ainda mantiver um main.cpp na raiz, declare-o aqui:
add_executable(Main main.cpp)