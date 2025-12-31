#include <iostream>
#include <string>
#include<vector>
#include <sys/stat.h>
#include <cstdlib> 
#include <unistd.h>
#include <sys/wait.h>
#include <sstream>
#include <limits.h>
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
vector<string> split_args(const string& input) {
    vector<string> args;
    string temp;
    istringstream iss(input);
    while (iss >> temp) {
        args.push_back(temp);
    }
    return args;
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
  if(s=="pwd"){
    char cwd[PATH_MAX];
    if(getcwd(cwd,sizeof(cwd))!=nullptr){
      cout<<cwd<<endl;
    }
    else{
      perror("pwd");
    }
    continue;
  }
  if(input.size()>=2 && input[0]=='c' && input[1]=='d'){
    string dir=input.substr(3);
    if(dir.empty()){
      cerr<<"cd: missing argument"<<endl;
      continue;
    }
    while(!dir.empty() && dir[0]==' ')dir.erase(0,1);
    if(chdir(dir.c_str())==0){
    }
    else if(dir=="~"){
      const char* home=getenv("HOME");
      if(home==nullptr){
        cerr<<"cd: HOME not set"<<endl;
        continue;
      }   
      if(chdir(home)!=0){
          cerr<<"cd: "<<home<<": No such file or directory"<<endl;
      }
      continue;
    }
    else{
      cout<<"cd: "<<dir<<": No such file or directory"<<endl;
    }
    continue;
  }
  if(s=="type"){
    string x=input.substr(5);
    if(x=="echo" || x=="type" || x=="exit" || x=="pwd" || x=="cd"){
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
  vector<string> args=split_args(input);
  if(args.empty())continue;
  string cmd=args[0];
  string full=find_executable (cmd,path_dirs);
  if(!full.empty()){
    vector<char*> argv;
    for(auto &arg:args){
      argv.push_back(const_cast<char*>(arg.c_str()));
    }
    argv.push_back(nullptr);
    pid_t pid=fork();
    if(pid==0){
      execv(full.c_str(),argv.data());
      perror("execv");
      exit(1);  
    }
    else if(pid>0){
      wait(nullptr);
    }
    else{
      perror("fork");
    }
    continue;
  }
  cout<<input<<": command not found"<<endl;
  }
   return 0;
}
