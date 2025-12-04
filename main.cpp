#include "AVL_posts.h"

class AVL_listfriends{
    private:
    struct Fnode{
    string name;//private so that cant be changed
    Fnode*left;Fnode*right;int height;
    Fnode(string name){
        this->name=name;
        height=0;left=nullptr;right=nullptr;
    }
    };
    Fnode* root;int totalfriends;
    int height(Fnode* node){
        if(node==nullptr)return -1;
        return node->height;
    }
    int get_balance(Fnode*node){
        if(node==nullptr)return 0;
        return (height(node->left)-height(node->right));
    }
    Fnode* leftrotate(Fnode* x){
        Fnode*y=x->right;
        Fnode*temp=y->left;
        x->right=temp;
        y->left=x;
        x->height=1+max(height(x->left),height(x->right));
        y->height=1+max(height(y->left),height(y->right));
        return y;
    }
    Fnode* rightrotate(Fnode* x){
        Fnode*y=x->left;
        Fnode*temp=y->right;
        x->left=temp;
        y->right=x;
        x->height=1+max(height(x->left),height(x->right));
        y->height=1+max(height(y->left),height(y->right));
        return y;
    }

    Fnode* insert(Fnode* node,string name){
        if(node==nullptr){
            return new Fnode(name);
        }
        if(name<node->name){
            node->left=insert(node->left,name);
        }else{
            node->right=insert(node->right,name);
        }
        node->height=1+max(height(node->left),height(node->right));
        int balance=get_balance(node);
        if(balance<=1&&balance>=-1)return node;
        if(balance==2){
            int t=get_balance(node->left);
            if(t==1){
                return rightrotate(node);
            }
            else{
                node->left=leftrotate(node->left);
                return rightrotate(node);
            }
        }else{
            int t=get_balance(node->right);
            if(t==-1){
                return leftrotate(node);
            }
            else{
                node->right=rightrotate(node->right);
                return leftrotate(node);
            }
        }
        return node;
    }

    public:
    AVL_listfriends(){
        root=nullptr;totalfriends=0;
    }
    void add(string name){
        root=insert(root,name);totalfriends++;
    }
    void inorder(){
        if(root==nullptr)return;
        stack<Fnode*>s;
        Fnode* cur=root;
        while(cur!=nullptr||!s.empty()){
            while(cur!=nullptr){
                s.push(cur);
                cur=cur->left;
            }
            cur=s.top();s.pop();
            cout<<cur->name<<' ';
            cur=cur->right;
        }cout<<endl;
    }
    int size(){
        return totalfriends;
    }
    bool find(string name){
        Fnode* cur=root;
        while(cur!=nullptr){
            if(cur->name==name)return true;
            else if(name<cur->name){
                cur=cur->left;
            }else{
                cur=cur->right;
            }
        }
        return false;
    }
};



class AVL_suggestfriends{
    // node will have user* and count
    private:
    struct Snode{
        string name;
        int count;
        Snode* left;Snode* right;int height;
        Snode(string name,int count){
            this->name=name;this->count=count;
            height=0;left=nullptr;right=nullptr;    
        }
    };
    Snode* root;int totalnodes;
    int height(Snode* node){
        if(node==nullptr)return -1;
        return node->height;
    }
    int get_balance(Snode*node){
        if(node==nullptr)return 0;
        return (height(node->left)-height(node->right));
    }
    Snode* leftrotate(Snode* x){
        Snode*y=x->right;
        Snode*temp=y->left;
        x->right=temp;
        y->left=x;
        x->height=1+max(height(x->left),height(x->right));
        y->height=1+max(height(y->left),height(y->right));
        return y;
    }
    Snode* rightrotate(Snode* x){
        Snode*y=x->left;
        Snode*temp=y->right;
        x->left=temp;
        y->right=x;
        x->height=1+max(height(x->left),height(x->right));
        y->height=1+max(height(y->left),height(y->right));
        return y;
    }
    Snode* insert(Snode* node,string name,int count){
        if(node==nullptr){
            return new Snode(name,count);
        }
        if(node->count>count){
            node->left=insert(node->left,name,count);
        }else if(node->count<count){
            node->right=insert(node->right,name,count);
        }
        else{//lexographically smaller name is higher priority
            if(name>node->name){
                node->left=insert(node->left,name,count);
            }else{
                node->right=insert(node->right,name,count);
            }
        }
        node->height=1+max(height(node->left),height(node->right));
        int balance=get_balance(node);
        if(balance<=1&&balance>=-1)return node;
        if(balance==2){
            int t=get_balance(node->left);
            if(t==1){
                return rightrotate(node);
            }
            else{
                node->left=leftrotate(node->left);
                return rightrotate(node);
            }
        }else{
            int t=get_balance(node->right);
            if(t==-1){
                return leftrotate(node);
            }
            else{
                node->right=rightrotate(node->right);
                return leftrotate(node);
            }
        }
        return node;
    }
    Snode* del(Snode* node,string name,int count){
        if(node==nullptr){
            return node;
        }
        if(node->count>count){
            node->left=del(node->left,name,count);
        }else if(node->count<count){
            node->right=del(node->right,name,count);
        }else{
            if(name>node->name){
                node->left=del(node->left, name,count);
            }else if(name<node->name){
                node->right=del(node->right,name,count);
            }
            else{
                //found the node to be deleted
                if(node->left==nullptr||node->right==nullptr){
                    Snode* temp=node->left?node->left:node->right;
                    if(temp==nullptr){
                        //no child case
                        temp=node;
                        node=nullptr;
                    }else{
                        //one child case
                        *node=*temp;
                    }
                    delete temp;
                }else{
                    //two children case
                    Snode* temp=node->right;
                    while(temp->left!=nullptr){
                        temp=temp->left;
                    }
                    node->name=temp->name;
                    node->count=temp->count;
                    node->right=del(node->right,temp->name,temp->count);
                }
                if(node==nullptr)return node;
            }
        }
        node->height=1+max(height(node->left),height(node->right));
        int balance=get_balance(node);
        if(balance<=1&&balance>=-1)return node;
        if(balance==2){
            int t=get_balance(node->left);
            if(t>=0){
                return rightrotate(node);
            }
            else{
                node->left=leftrotate(node->left);
                return rightrotate(node);
            }
        }else{
            int t=get_balance(node->right);
            if(t<=0){
                return leftrotate(node);
            }
            else{
                node->right=rightrotate(node->right);
                return leftrotate(node);
            }
        }
        return node;
    }
    public:
    AVL_suggestfriends(){
        root=nullptr;totalnodes=0;
    }

    void add(string name){
        root=insert(root,name,1);totalnodes++;
    }
    void update(string name,int count){
        root=del(root,name,count);
        root=insert(root,name,count+1);
    }
    void reduce(string name,int count){
        if(count==1){
            root=del(root,name,count);totalnodes--;
            return;
        }
        root=del(root,name,count);
        root=insert(root,name,count-1);
    }
    void dele(string name,int count){
        root=del(root,name,count);totalnodes--;
    }
    void outorder(int n){
        if(root==nullptr){
            cout<<"no suggested friends available "<<endl;return;
        }
        stack<Snode*>s;
        Snode* cur=root;int count=0,m=min(n,totalnodes);
        cout<<"Showing top "<<m<<" suggested friends "<<endl;
        while(cur!=nullptr||!s.empty()){
            while(cur!=nullptr){
                s.push(cur);
                cur=cur->right;
            }
            cur=s.top();s.pop();
            cout<<cur->name<<" with "<<cur->count<<" mutual friends "<<endl;
            count++;
            if(count==n)break;
            cur=cur->left;
        }
        if(m <n)cout<<"there were less than "<<n<<" suggested friends "<<endl;
    }
};
    // insert,delete,update,outorder functions to be added
class user{
    private:
    string username;
    // map<string,int>friendlist;
    AVL_posts myposts;
    AVL_listfriends myfriends;
    AVL_suggestfriends onestepf;
    map<string,int>onestep;
    public:
    vector<user*>friends;
    user(string name){
        username=name;
    }
    int addfriend(user*user2){//most complicated function
        if(myfriends.find(user2->username)){
            return 0;
        }
        if(onestep.find(user2->username)==onestep.end()){
            for(auto it:user2->friends){
                if(onestep.find(it->username)!=onestep.end()){
                    int c=onestep[it->username];
                    onestepf.update(it->username,c);
                    onestep[it->username]++;
                }else{
                    onestep[it->username]=1;onestepf.add(it->username);
                }
                auto &x=it->onestep;
                auto &y=it->onestepf;
                if(x.find(this->username)!=x.end()){
                    int c=x[this->username];
                    y.update(this->username,c);
                    x[this->username]++;
                }else{
                    y.add(this->username);
                    x[this->username]=1;
            }}
            for(auto it:this->friends){
                if(user2->onestep.find(it->username)!=user2->onestep.end()){
                    int c=user2->onestep[it->username];
                    user2->onestepf.update(it->username,c);
                    user2->onestep[it->username]++;
                }else{
                    user2->onestep[it->username]=1;user2->onestepf.add(it->username);
                }
                auto &x=it->onestep;
                auto &y=it->onestepf;
                if(x.find(user2->username)!=x.end()){
                    int c=x[user2->username];
                    y.update(user2->username,c);
                    x[user2->username]++;
                }else{
                    y.add(user2->username);
                    x[user2->username]=1;
                }
            }
            myfriends.add(user2->username);friends.push_back(user2);user2->myfriends.add(this->username);
            user2->friends.push_back(this);
        }else{
            for(auto it:this->friends){
                if(user2->myfriends.find(it->username)){
                    continue;
                }
                auto &x=it->onestep;
                auto &y=it->onestepf;
                if(x.find(user2->username)!=x.end()){
                    int c=x[user2->username];
                    y.update(user2->username,c);
                    x[user2->username]++;
                    user2->onestepf.update(it->username,user2->onestep[it->username]);
                    user2->onestep[it->username]++;
                }else{
                    y.add(user2->username);
                    x[user2->username]=1;user2->onestepf.add(it->username);
                    user2->onestep[it->username]=1;
                }
            }
            for(auto it:user2->friends){
                if(myfriends.find(it->username)){
                    continue;
                }
                auto &x=it->onestep;
                auto &y=it->onestepf;
                if(x.find(this->username)!=x.end()){
                    int c=x[this->username];
                    y.update(this->username,c);
                    x[this->username]++;onestepf.update(it->username,onestep[it->username]);
                    onestep[it->username]++;
                }else{
                    y.add(this->username);
                    x[this->username]=1;onestepf.add(it->username);
                    onestep[it->username]=1;
                }
            }
            myfriends.add(user2->username);user2->myfriends.add(this->username);
            this->friends.push_back(user2);user2->friends.push_back(this);
            onestepf.dele(user2->username,onestep[user2->username]);
            onestep.erase(user2->username);user2->onestepf.dele(this->username,user2->onestep[this->username]);
            user2->onestep.erase(this->username);  
        }
        return 1;
    }
    void List_friends(){
        if(myfriends.size()==0){
            cout<<username<<" sadly has no friends"<<endl;return;
        }
        cout<<username<<" has all these friends:"<<endl;
        myfriends.inorder();
    }
    
    void suggest_friend(int n){
        if(n==0){cout<<"atleast ask for something bruhh "<<endl;
            return;
        }
        onestepf.outorder(n);
    }
    int degree_of_sep(string uname2){
        if(myfriends.find(uname2))return 1;
        if(onestep.find(uname2)!=onestep.end())return 2;
        queue<pair<int,pair<user*,user*>>>q;
        map<string,bool>visited;
        for(auto it:friends){
            q.push({1,{it,this}});visited[it->getname()]=1;
        }
        while(!q.empty()){
            auto& front_element = q.front();
            int dist = front_element.first;
            user* cur = front_element.second.first;
            user* par = front_element.second.second;q.pop();
            for(auto it:cur->friends){
                if(it==par)continue;
                if(it->getname()==uname2)return dist+1;
                if(!visited[it->getname()]){
                    q.push({dist+1,{it,cur}});
                    visited[it->getname()]=1;
                }
            }
        }return -1;
    }
    void addpost(string content){
        time_t curtime = time(nullptr);
        myposts.addnewpost(content,curtime);
    }

    void outputposts(int n){
        myposts.outorder(n);   
    }

    string getname(){
        return username;
    }
};
string uni="abcdefghijklmnopqrstuvwxyz";
string return_username(string name){
    string ret="";
    for(auto ch:name){
        if(ch<='Z'&&ch>='A'){
            ret+=uni[ch-'A'];
        }else{
            ret+=ch;
        }
    }
    return ret;
}
bool check(string s){
    for(auto ch:s){
        if(ch<'0'||ch>'9')return false;
    }
    return true;
}
vector<string> parse(string s,char delim){
    vector<string>res;string cur="";
    for(auto ch:s){
        if(ch==delim){
            if(cur.size()>0)res.push_back(cur);
            cur="";
        }else{
            cur+=ch;
        }
    }
    if(cur.size()>0)res.push_back(cur);
    return res;
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    map<string,user*>allusers;
    string command;
    while(true){
        cout<<"Enter command: "<<endl;
        getline(cin,command);
        vector<string>parts=parse(command,' ');
        if(parts.size()==0)continue;
        parts[0]=return_username(parts[0]);
        if(parts[0]=="add_user"){
            if(parts.size()!=2){
                cout<<"Insufficient arguments"<<endl;continue;
            }
            string uname=return_username(parts[1]);
            if(allusers.find(uname)!=allusers.end()){
                cout<<"Username already taken!!"<<endl;continue;
            }
            user* newuser=new user(uname);
            allusers[uname]=newuser;
            cout<<"User created successfully with username: "<<uname<<endl;
        }else if(parts[0]=="add_friend"){
            if(parts.size()!=3){
                cout<<"Insufficient arguments"<<endl;continue;
            }
            string uname1=return_username(parts[1]);
            string uname2=return_username(parts[2]);
            if(allusers.find(uname1)==allusers.end()){
                cout<<"User "<<uname1<<" does not exist!!"<<endl;continue;
            }
            if(allusers.find(uname2)==allusers.end()){
                cout<<"User "<<uname2<<" does not exist!!"<<endl;continue;
            }
            int x=allusers[uname1]->addfriend(allusers[uname2]);
            // allusers[uname2]->addfriend(allusers[uname1]);
            if(x)cout<<"Friend added successfully: "<<uname1<<" <-> "<<uname2<<endl;
            else cout<<"they are already friends!!"<<endl;
        }else if(parts[0]=="list_friends"){
            if(parts.size()!=2){
                cout<<"Insufficient arguments"<<endl;continue;
            }
            string uname=return_username(parts[1]);
            if(allusers.find(uname)==allusers.end()){
                cout<<"User "<<uname<<" does not exist!!"<<endl;continue;
            }
            allusers[uname]->List_friends();
        }else if(parts[0]=="suggest_friends"){
            if(parts.size()!=3){
                cout<<"Insufficient arguments"<<endl;continue;
            }
            string uname=return_username(parts[1]);
            bool isnum=check(parts[2]);
            if(!isnum){
                cout<<"Invalid input for the number of suggestions"<<endl;continue;
            }
            if(allusers.find(uname)==allusers.end()){
                cout<<"User "<<uname<<" does not exist!!"<<endl;continue;
            }
            allusers[uname]->suggest_friend(stoi(parts[2]));
        }else if(parts[0]=="degree_of_separation"){
            if(parts.size()!=3){
                cout<<"Insufficient arguments"<<endl;continue;
            }
            string uname1=return_username(parts[1]);
            string uname2=return_username(parts[2]);
            if(allusers.find(uname1)==allusers.end()){
                cout<<"User "<<uname1<<" does not exist!!"<<endl;continue;
            }
            if(allusers.find(uname2)==allusers.end()){
                cout<<"User "<<uname2<<" does not exist!!"<<endl;continue;
            }
            int y=allusers[uname1]->degree_of_sep(uname2);
            if(y==-1){
                cout<<"No connection between "<<uname1<<" and "<<uname2<<endl;  
            }else{
                cout<<"Degree of separation between "<<uname1<<" and "<<uname2<<" is: "<<y<<endl;
            }
        }else if(parts[0]=="add_post"){
            if(parts.size()<3){
                cout<<"Insufficient arguments"<<endl;continue;
            }
            string uname=return_username(parts[1]);
            if(allusers.find(uname)==allusers.end()){
                cout<<"User "<<uname<<" does not exist!!"<<endl;continue;
            }
            string content="";
            for(int i=2;i<(int)parts.size();i++){
                content+=parts[i];
                if(i!=(int)parts.size()-1)content+=' ';
            }
            allusers[uname]->addpost(content);
        }else if(parts[0]=="output_posts"){
            if(parts.size()!=3){
                cout<<"Insufficient arguments"<<endl;continue;
            }
            string uname=return_username(parts[1]);
            bool isnum=check(parts[2]);
            if(!isnum){
                cout<<"Invalid input for the number of posts"<<endl;continue;
            }
            if(allusers.find(uname)==allusers.end()){
                cout<<"User "<<uname<<" does not exist!!"<<endl;continue;
            }
            allusers[uname]->outputposts(stoi(parts[2]));
        }
        else if(return_username(parts[0])=="exit"){//any case will do
            break;
        }
        else{
            cout<<"Invalid command ,enter again"<<endl;
        }
    }
    return 0;

}