//-----------------------------------------------------------------------------
//
// Logan Reynoso
// DictionaryTest.cpp
// A test client for the Dictionary ADT
//-----------------------------------------------------------------------------
#include<iostream>
#include<string>
#include<stdexcept>
#include "Dictionary.h"

using namespace std;

int main(){

   string keys[] = {
      "mango",
      "apple",
      "peach",
      "banana",
      "orange",
      "grape",
      "kiwi",
      "plum",
      "cherry",
      "lime",
      "lemon",
      "pear"
   };

   string removeKeys[] = {
      "banana",
      "orange",
      "mango",
      "kiwi"
   };

   Dictionary A;
   Dictionary B;

   cout << endl;

   // insert some pairs into A
   for(int i = 0; i < 12; i++){
      A.setValue(keys[i], i+1);
   }

   // print A
   cout << "A.size() = " << A.size() << endl;
   cout << A << endl;

   // test overwrite of existing values
   A.setValue("apple", 100);
   A.setValue("pear", 200);

   cout << "A after overwriting apple and pear:" << endl;
   cout << "A.size() = " << A.size() << endl;
   cout << A << endl;

   // test assignment operator
   B = A;
   cout << "B after B = A:" << endl;
   cout << "B.size() = " << B.size() << endl;
   cout << B << endl;

   // change B and make sure A stays unchanged
   B.setValue("grape", 300);
   B.setValue("lime", 400);

   cout << "A after changing B:" << endl;
   cout << A << endl;

   cout << "B after changing B:" << endl;
   cout << B << endl;

   // test copy constructor
   Dictionary C = B;
   cout << "C after copy constructor from B:" << endl;
   cout << "C.size() = " << C.size() << endl;
   cout << C << endl;

   // compare contents
   cout << "A==B is " << (A==B ? "true" : "false") << endl;
   cout << "B==C is " << (B==C ? "true" : "false") << endl;
   cout << "A==C is " << (A==C ? "true" : "false") << endl;
   cout << endl;

   // compare tree structure/coloring through pre_string()
   cout << "B pre-order:" << endl;
   cout << B.pre_string() << endl;

   cout << "C pre-order:" << endl;
   cout << C.pre_string() << endl;

   cout << "copy constructor creates identical trees:" << endl;
   cout << ((B.pre_string() == C.pre_string()) ? "true" : "false") << endl;
   cout << endl;

   // test getValue() reference
   cout << "A.getValue(\"cherry\") = " << A.getValue("cherry") << endl;
   A.getValue("cherry") += 50;
   cout << "A.getValue(\"cherry\") = " << A.getValue("cherry") << endl;
   cout << endl;

   // check iterator forward
   cout << "forward iteration on A:" << endl;
   for(A.begin(); A.hasCurrent(); A.next()){
      cout << "(" << A.currentKey() << ", " << A.currentVal() << ")" << endl;
   }
   cout << endl;

   // check iterator reverse
   cout << "reverse iteration on A:" << endl;
   for(A.end(); A.hasCurrent(); A.prev()){
      cout << "(" << A.currentKey() << ", " << A.currentVal() << ")" << endl;
   }
   cout << endl;

   // remove some keys from A
   for(int i = 0; i < 4; i++){
      A.remove(removeKeys[i]);
   }

   cout << "A after removals:" << endl;
   cout << "A.size() = " << A.size() << endl;
   cout << A << endl;

   cout << "A pre-order after removals:" << endl;
   cout << A.pre_string() << endl;

   // test clear()
   A.clear();
   cout << "A after clear():" << endl;
   cout << "A.size() = " << A.size() << endl;
   cout << A << endl;

   // test exceptions
   cout << "testing pre-condition errors:" << endl;

   try{
      A.getValue("apple");
   }catch(logic_error& e){
      cout << e.what() << endl;
      cout << "   continuing without interruption" << endl;
   }

   try{
      A.remove("apple");
   }catch(logic_error& e){
      cout << e.what() << endl;
      cout << "   continuing without interruption" << endl;
   }

   try{
      A.currentKey();
   }catch(logic_error& e){
      cout << e.what() << endl;
      cout << "   continuing without interruption" << endl;
   }

   try{
      A.currentVal();
   }catch(logic_error& e){
      cout << e.what() << endl;
      cout << "   continuing without interruption" << endl;
   }

   try{
      A.next();
   }catch(logic_error& e){
      cout << e.what() << endl;
      cout << "   continuing without interruption" << endl;
   }

   try{
      A.prev();
   }catch(logic_error& e){
      cout << e.what() << endl;
      cout << "   continuing without interruption" << endl;
   }

   cout << endl;

   return EXIT_SUCCESS;
}