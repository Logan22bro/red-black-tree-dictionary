//-----------------------------------------------------------------------------
//
// Logan Reynoso
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
// Words.cpp
// Reads an input file, parses it into individual words, discards duplicates,
// then outputs the sorted index list followed by the unique words in
// alphabetical order.
//-----------------------------------------------------------------------------

#include<iostream>
#include<fstream>
#include<string>
#include<cstdlib>
#include<algorithm>
#include "Dictionary.h"

using namespace std;

int main(int argc, char * argv[]){

   ifstream in;
   ofstream out;
   string line;
   string token;
   size_t begin, end, len;
   int index;
   Dictionary D;

   string delim = " \n\r\f\v\t\n\r\\\"\',<.>/?;:[{]}|`~!@#$%^&*()-_=+0123456789";

   // check command line for correct number of arguments
   if( argc != 3 ){
      cerr << "Usage: " << argv[0] << " <input file> <output file>" << endl;
      return(EXIT_FAILURE);
   }

   // open files for reading and writing
   in.open(argv[1]);
   if( !in.is_open() ){
      cerr << "Unable to open file " << argv[1] << " for reading" << endl;
      return(EXIT_FAILURE);
   }

   out.open(argv[2]);
   if( !out.is_open() ){
      cerr << "Unable to open file " << argv[2] << " for writing" << endl;
      return(EXIT_FAILURE);
   }

   // read each line and tokenize into words
   index = 0;
   while( getline(in, line) ){
      len = line.length();

      begin = min(line.find_first_not_of(delim, 0), len);
      end   = min(line.find_first_of(delim, begin), len);
      token = line.substr(begin, end-begin);

      while( token != "" ){
         if( !D.contains(token) ){
            D.setValue(token, index);
            index++;
         }

         begin = min(line.find_first_not_of(delim, end+1), len);
         end   = min(line.find_first_of(delim, begin), len);
         token = line.substr(begin, end-begin);
      }
   }

   // first line: list of indices in sorted-word order
   out << "(";
   D.begin();
   while( D.hasCurrent() ){
      out << D.currentVal();
      D.next();
      if( D.hasCurrent() ){
         out << ", ";
      }
   }
   out << ")" << endl;

   // second line: blank
   out << endl;

   // remaining lines: sorted words
   for( D.begin(); D.hasCurrent(); D.next() ){
      out << D.currentKey() << endl;
   }

   // close files
   in.close();
   out.close();

   return(EXIT_SUCCESS);
}