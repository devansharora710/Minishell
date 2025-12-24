#include <iostream>
#include <string>
#include<vector>
#include <sys/stat.h>
#include <cstdlib> 
#include <unistd.h>
using namespace std;
vector<string> split_path( const string &s){
  vector<string> dirs;
  string curr="";
  for(char c:s){
    if(c==':'){
      if(!curr.empty())dirs.push_back(curr);
      curr="";
    }
    else{
      curr.push_back(c);
    }
  }
  if(!curr.empty())dirs.push_back(curr);
  return dirs;
}
string find_executable(const string& cmd,const vector<string>&path_dirs){
  struct stat st;
  for(const auto& dir:path_dirs){
    string full=dir+"/"+cmd;
    if(stat(full.c_str(),&st)==0 && S_ISREG(st.st_mode) && access(full.c_str(),X_OK)==0){
      return full;
    }
  }
  return "";
}
int main() {
  // Flush after every std::cout / std:cerr
  cout << std::unitbuf;
  cerr << std::unitbuf;

  // TODO: Uncomment the code below to pass the first stage
  const char* path_raw=getenv("PATH");
  vector<string> path_dirs;
  if(path_raw!=nullptr){
    string path_str=path_raw;
    path_dirs=split_path(path_str);
  }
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
    string x=input.substr(5);
    if(x=="echo" || x=="type" || x=="exit"){
      cout<<x<<" is a shell builtin"<<endl;
      continue;
    }
    string full=find_executable(x,path_dirs);
    if(!full.empty()){
      cout<<x<<" is "<<full<<endl;
      continue;
    }
    cout<<x<<": not found"<<endl;
    continue;
  }
  cout<<input<<": command not found"<<endl;
  }
   return 0;
}
