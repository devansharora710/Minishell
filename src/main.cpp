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
  if(input.size()>4){
    string s=input.substr(0,4);
    if(s=="echo"){
      for(int i=5;i<input.size();i++){
        cout<<input[i];
      }
      cout<<endl;
    }
    else{
      cout<<input<<": command not found"<<endl;
    }
    continue;
  }
  cout<<input<<": command not found"<<endl;
  }
   return 0;
}
