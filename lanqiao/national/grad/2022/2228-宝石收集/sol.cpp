//核心逻辑：Tarjan缩点（dp的前提），拓扑排序，DP(思考方向) 
#include <bits/stdc++.h>
using namespace std;
//找出所有强连通分量Tarjan算法 
struct TarjanSCC{
    int cnt=0,sccCnt=0,N; //cnt相当于timer 时间戳   N节点数  sccCnt 强连通分量的数量 
    vector<int> dfn,low,scc; //分别存储节点的时间戳、追溯值、所属强连通分量的编号
    stack<int>s; //辅助栈 用于Tarjan算法过程存储节点 
    vector<vector<int>>g;
    
//结构体 成员函数默认为公有 public 
    TarjanSCC(int n,const vector<vector<int>>& adj):N(n),g(adj){
        dfn.assign(N,-1);
        low.assign(N,-1);
        scc.assign(N,-1);
    } 
    
    void tarjan(int u){
        dfn[u]=low[u]=++cnt;
        s.push(u);
        for(int v:g[u]){
            if(dfn[v]==-1){//未访问节点 树枝边 
                tarjan(v);
                low[u]=min(low[u],low[v]);
            }
            else if(scc[v]==-1) { //返祖边 
                low[u]=min(low[u],dfn[v]);
            }
        }
        if(low[u]==dfn[u]){
            //sccCnt++;  注意这里的位置 会直接影响后面开数组大小  会不会越界
            int x;
            do{
                x=s.top(); s.pop();
                scc[x]=sccCnt;
            }while(x!=u);
            sccCnt++;  //原图中的强连通分量的数量，也相当于新图中的节点数量 
        }
    }
    void fscc(){
        for(int i=0;i<N;i++) if(dfn[i]==-1) tarjan(i);
    }//因为可能有多个独立子图？理解正确，Tarjan是以DFS为核心的算法，DFS只能遍历连通图 
};
//结构体初始化节点（缩点后）信息 
struct Node{
    int redCnt=0,cnt=0;
};
// 重新建图(新的就是DAG了)
/*参数：edges:原图的邻接表
        newIds:缩点后的强连通分量编号数组
        newCnt:新图的节点数量
        inDegree:新图中每个节点的入度数组 */ 
         
vector<vector<int>> getNewGraph(const vector<vector<int>> & edges,const vector<int> & newIds, int newCnt,vector<int> & inDegree){
    vector<vector<int>> g(newCnt); //这里有超内存问题？
    
    //因为u=newIds[]数组中 缩点后的强连通分量编号数组  而前面的编号sccCnt是从1开始的
    for(int from=0;from<edges.size();from++){
        for(int to:edges[from]){
            int u=newIds[from],v=newIds[to];
            if(u!=v) {
                g[u].push_back(v);
                inDegree[v]++;
            }
        }
    }
    return g;
} 

//solve函数 主逻辑函数，用于求解问题 
int solve(int N,const string & gems,const vector<vector<int>> & e){
    vector<vector<int>> edges(N);
    for(auto &edge:e){ //??
        if(edge[0]!=edge[1]) 
           edges[edge[0]].push_back(edge[1]);
    }
    TarjanSCC scc(N,edges);
    scc.fscc();//这个scc()是结构体中的函数 
    vector<int> ids=scc.scc;  //这个scc是结构体中的数组   存储强连通分量编号的数组
    int sccCnt=scc.sccCnt; 
    
    vector<int> inDegree(sccCnt,0);
    //调用函数，重新建图 
    auto newEdges=getNewGraph(edges,ids,sccCnt,inDegree);
    
    vector<Node> nodes(sccCnt);
    for(int i=0;i<N;i++){
        if(gems[i]=='0') nodes[ids[i]].redCnt++;
        nodes[ids[i]].cnt++;
    }
    //定义状态： 
    //f[i,j]表示当前在 i 顶点（缩点后的强连通分量i），且持有 j 个红色宝石的状态下，最多持有的总宝石数量。借助  总=红+蓝
    vector<vector<int>> f(sccCnt,vector<int>(N+1,0));
    queue<int>q; // 1.遍历DAG（类似于拓扑排序） 
    //初始状态：入度为0的节点 
    for(int i=0;i<sccCnt;i++){
        if(inDegree[i]==0){
            q.push(i); //将入度为0的点加入队列 
            f[i][nodes[i].redCnt]=nodes[i].cnt; //初始化为当前节点（缩点后）宝石的总数量
        }
    }
    //状态转移 ，2.用dp的思想在DAG上求最优解 ++
    int ans=0;
    while(!q.empty()){
        int cur=q.front(); q.pop();
        for(int j=0;j<=N;j++)
          if(f[cur][j]) ans=max(ans,min(j,f[cur][j]-j));
          //因为要求能合成紫宝石的数量，所以取红/蓝中的较小值 。依次更新直到得到最大值 
        for(int v:newEdges[cur]){ //枚举队头节点的所有出边 
            auto & nv=nodes[v];
            for(int j=0;j<=N;j++){
                if(f[cur][j] && j+nv.redCnt<=N)
                        f[v][j+nv.redCnt]=max(f[v][j+nv.redCnt],f[cur][j]+nv.cnt);
            }
            if(--inDegree[v]==0) q.push(v);
        }
    }
    return ans;
}

int main(){
    int n,m;cin>>n;
    string gems; //cin.ignore(); getline(cin,gems); 需注意处理前序输入残留的换行符
    //用于输入带有空格的，没空格直接用cin即可
    cin>>gems;
    cin>>m;
    vector<vector<int>> e(m,vector<int>(2));
    for(int i=0;i<m;i++) cin>>e[i][0]>>e[i][1]; //边的存储方式，例如e[0]={1,2}：从节点1到节点2的有向边 
    //表示一条边，为什么用这种表示？，这应该是第三种的表示了 
    cout<<solve(n,gems,e)<<endl;
    return 0;
}
