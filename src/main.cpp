#include <iostream>
#include <string>
using namespace std;
int main() {
  // Flush after every std::cout / std:cerr
  cout << std::unitbuf;
  cerr << std::unitbuf;

  // TODO: Uncomment the code below to pass the first stage
  while(true){
   cout << "$ ";
  string input;
  getline(cin,input);
  if(input=="exit")break;
  string s=input.substr(0,4);
  if(s=="echo"){
    for(int i=5;i<input.size();i++){
      cout<<input[i];
    }
    cout<<endl;
    continue;
  }
  if(s=="type"){
    string x=input.substr(5,4);
    if(x=="echo" || x=="type" || x=="exit"){
      cout<<x<<" is a shell builtin"<<endl;
      continue;
    }
    else{
      x=input.substr(5,input.size()-5);
      cout<<x<<": not found"<<endl;
      continue;
    }
  }
  cout<<input<<": command not found"<<endl;
  }
   return 0;
}
