#include<iostream>
#include<vector>
using namespace std;

void ring_election(vector<int>&process,int n,int intializer)
{
    cout<<"ring election"<<endl;
    cout<<"intializer = "<<process[intializer]<<endl;
    int maxid = process[intializer];
    for(int i = 1;i < process.size();i++)
    {
        int next = (intializer + i) % n;
        cout<<"message passed to "<<process[next]<<endl;
        if(process[next] > maxid)
        {
            maxid = process[next];
        }
    }
    cout<<"the max coordinator is = "<<maxid<<endl;
    cout<<endl;
}

void bully_election(vector<int>&process,int n,int intializer)
{
    cout<<"bully election"<<endl;
    cout<<"intializer = "<<process[intializer]<<endl;
    int maxid = process[intializer];
    for(int i = 0;i < process.size();i++)
    {
        if(process[i] > process[intializer])
        {
            cout<<"message passed to "<<process[i]<<endl;
            //thisi is the reply coming from process that i m the bigger right??
            if(process[i] > maxid)
            {
                maxid = process[i];
            }
        }
    }
    cout<<"the max coordinator is = "<<maxid<<endl;
    cout<<endl;
}

int main()
{
    vector<int>process = {1,2,7,5,0,9};
    int n = process.size();
    int intializer;
    cout<<"enter the intializer = ";
    cin>>intializer;
    ring_election(process,n,intializer);
    bully_election(process,n,intializer);
    return 0;
}

