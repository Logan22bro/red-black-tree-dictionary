//-----------------------------------------------------------------------------
//
// Logan Reynoso
//-----------------------------------------------------------------------------
// WordFrequency.cpp
// Reads an input file, parses it into individual words, converts each word to
// lowercase, then stores each word in a Dictionary along with its frequency.
// The resulting word-frequency list is written to the output file.
//-----------------------------------------------------------------------------

#include<iostream>
#include<fstream>
#include<string>
#include<cstdlib>
#include<algorithm>
#include<cctype>
#include "Dictionary.h"

using namespace std;

int main(int argc, char* argv[]){

   ifstream in;
   ofstream out;
   string line;
   string token;
   size_t begin, end, len;
   Dictionary D;

   string delim = " \t\n\r\\\"\',<.>/?;:[{]}|`~!@#$%^&*()-_=+0123456789";

   //check command line
   if(argc != 3){
      cerr << "Usage: " << argv[0] << " <input file> <output file>" << endl;
      return(EXIT_FAILURE);
   }

   //open
   in.open(argv[1]);
   if(!in.is_open()){
      cerr << "Unable to open file " << argv[1] << " for reading" << endl;
      return(EXIT_FAILURE);
   }

   out.open(argv[2]);
   if(!out.is_open()){
      cerr << "Unable to open file " << argv[2] << " for writing" << endl;
      return(EXIT_FAILURE);
   }

   //read each line and tokenize into words
   while(getline(in, line)){
      len = line.length();

      begin = min(line.find_first_not_of(delim, 0), len);
      end   = min(line.find_first_of(delim, begin), len);
      token = line.substr(begin, end-begin);

      while(token != ""){
         transform(token.begin(), token.end(), token.begin(), ::tolower);

         if(D.contains(token)){
            D.getValue(token)++;
         }else{
            D.setValue(token, 1);
         }

         begin = min(line.find_first_not_of(delim, end+1), len);
         end   = min(line.find_first_of(delim, begin), len);
         token = line.substr(begin, end-begin);
      }
   }

   //output
   out << D;

   //closing files
   in.close();
   out.close();

   return(EXIT_SUCCESS);
}