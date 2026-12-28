/* Paw & Day desktop launcher: Windows x64, embedded HTML, local-only HTTP. */
typedef unsigned long long U64;
typedef unsigned int U32;
typedef unsigned short U16;
typedef unsigned char U8;
typedef long long I64;
typedef void* H;
typedef __WCHAR_TYPE__ W;
#define N ((H)0)
#define API __attribute__((ms_abi))
#define DECL(ret,name,args) extern ret (API *name) args
DECL(U32,GetEnvironmentVariableW,(const W*,W*,U32));
DECL(U32,GetFileAttributesW,(const W*));
DECL(int,CreateDirectoryW,(const W*,H));
DECL(int,CreateProcessW,(const W*,W*,H,H,int,U32,H,const W*,H,H));
DECL(H,CreateJobObjectW,(H,const W*));
DECL(int,SetInformationJobObject,(H,int,H,U32));
DECL(int,AssignProcessToJobObject,(H,H));
DECL(U32,ResumeThread,(H));
DECL(U32,WaitForSingleObject,(H,U32));
DECL(int,TerminateProcess,(H,U32));
DECL(int,CloseHandle,(H));
DECL(void,ExitProcess,(U32));
DECL(void,Sleep,(U32));
DECL(int,MessageBoxW,(H,const W*,const W*,U32));
DECL(int,WSAStartup,(U16,H));
DECL(int,WSACleanup,(void));
DECL(U64,socket,(int,int,int));
DECL(int,bind,(U64,const H,int));
DECL(int,listen,(U64,int));
DECL(U64,accept,(U64,H,H));
DECL(int,select,(int,H,H,H,H));
DECL(int,setsockopt,(U64,int,int,const H,int));
DECL(int,recv,(U64,char*,int,int));
DECL(int,send,(U64,const char*,int,int));
DECL(int,closesocket,(U64));
extern const char html_start[],html_end[];
#define BAD ((U64)-1)
static W edge[1024], profile[1024], cmd[4096], temp[1024];
static U8 wsadata[512], startup[104], procinfo[24], jobinfo[144];
static char req[16384],response[256];
static void zero(void* v,U32 n){U8*p=v;while(n--)*p++=0;}
static U32 slen(const char*s){U32 n=0;while(s[n])n++;return n;}
static U32 wlen(const W*s){U32 n=0;while(s[n])n++;return n;}
static void wcopy(W*d,const W*s){while((*d++=*s++));}
static void wcat(W*d,const W*s){wcopy(d+wlen(d),s);}
static void copy(char*d,const char*s){while((*d++=*s++));}
static void cat(char*d,const char*s){copy(d+slen(d),s);}
static int starts(const char*s,const char*p){while(*p){if(*s++!=*p++)return 0;}return 1;}
static int contains(const char*s,const char*p){while(*s){if(starts(s,p))return 1;s++;}return 0;}
static char lower(char c){return c>='A'&&c<='Z'?c+32:c;}
static int has_header(const char*s,const char*p){
 while(*s){const char*a=s,*b=p;while(*b&&*a&&lower(*a)==lower(*b)){a++;b++;}if(!*b)return 1;s++;}
 return 0;
}
static void num(char*d,U32 v){char tmp[16];int i=0;do{tmp[i++]=(char)('0'+v%10);v/=10;}while(v);while(i)*d++=tmp[--i];*d=0;}
static void msg(const W*s){MessageBoxW(N,s,L"毛日子 Paw & Day",0x10);}
static int envpath(W*d,const W*env,const W*suffix){
 U32 n=GetEnvironmentVariableW(env,d,1024);
 if(!n||n>=800)return 0;wcat(d,suffix);
 U32 a=GetFileAttributesW(d);return a!=0xffffffffu&&!(a&16);
}
static int browser(){
 return envpath(edge,L"ProgramFiles(x86)",L"\\Microsoft\\Edge\\Application\\msedge.exe")
 ||envpath(edge,L"ProgramFiles",L"\\Microsoft\\Edge\\Application\\msedge.exe")
 ||envpath(edge,L"LOCALAPPDATA",L"\\Microsoft\\Edge\\Application\\msedge.exe")
 ||envpath(edge,L"ProgramFiles",L"\\Google\\Chrome\\Application\\chrome.exe")
 ||envpath(edge,L"ProgramFiles(x86)",L"\\Google\\Chrome\\Application\\chrome.exe")
 ||envpath(edge,L"LOCALAPPDATA",L"\\Google\\Chrome\\Application\\chrome.exe");
}
static int send_all(U64 c,const char*p,U32 n){while(n){int take=n>65536?65536:(int)n;int k=send(c,p,take,0);if(k<=0)return 0;p+=k;n-=k;}return 1;}
static void reply(U64 c,const char*status,const char*type,const char*body,U32 n){
 copy(response,"HTTP/1.1 ");cat(response,status);cat(response,"\r\nContent-Type: ");cat(response,type);cat(response,"\r\nContent-Length: ");num(response+slen(response),n);cat(response,"\r\nConnection: close\r\nCache-Control: no-store\r\nX-Content-Type-Options: nosniff\r\n\r\n");
 if(send_all(c,response,slen(response)))send_all(c,body,n);
}
static int handle(U64 c){
 int timeout=1500;setsockopt(c,0xffff,0x1006,&timeout,4);setsockopt(c,0xffff,0x1005,&timeout,4);
 int n=0;
 while(n<(int)sizeof(req)-1){int k=recv(c,req+n,sizeof(req)-1-n,0);if(k<=0)return 0;n+=k;req[n]=0;if(contains(req,"\r\n\r\n"))break;}
 if(!contains(req,"\r\n\r\n"))return 0;
 if(starts(req,"GET / HTTP/")||starts(req,"GET /index.html HTTP/")){
 reply(c,"200 OK","text/html; charset=utf-8",html_start,(U32)(html_end-html_start));return 0;}
 if(starts(req,"POST /__exit HTTP/")&&has_header(req,"\r\nOrigin: http://127.0.0.1:47839\r\n")&&(has_header(req,"\r\nX-Paw-Day-Exit: 1\r\n")||has_header(req,"\r\nx-paw-day-exit: 1\r\n"))){
 reply(c,"200 OK","text/plain","OK",2);return 1;}
 reply(c,"404 Not Found","text/plain","Not found",9);return 0;
}
typedef struct { U32 count; U32 pad; U64 sockets[64]; } fds;
typedef struct { int sec,usec; } tv;
void API entry(void){
 if(!browser()){msg(L"找不到 Microsoft Edge 或 Google Chrome。請先安裝其中一款瀏覽器。");ExitProcess(1);}
 U32 n=GetEnvironmentVariableW(L"LOCALAPPDATA",profile,1024);
 if(!n||n>=800){msg(L"無法取得本機資料夾。");ExitProcess(1);}
 wcat(profile,L"\\PawDayShop");CreateDirectoryW(profile,N);wcat(profile,L"\\Browser");CreateDirectoryW(profile,N);
 if(WSAStartup(0x0202,wsadata)){msg(L"無法啟動本機連線。");ExitProcess(1);}
 U64 s=socket(2,1,6);
 if(s==BAD){msg(L"無法建立本機連線。");ExitProcess(1);}
 int exclusive=1;setsockopt(s,0xffff,~4,&exclusive,4);
 U8 addr[16]={2,0,0xba,0xdf,127,0,0,1}; /* 47839 = 0xbadf */
 if(bind(s,addr,16)||listen(s,16)){msg(L"毛日子已開啟，或本機連接埠 47839 正被其他程式使用。");closesocket(s);WSACleanup();ExitProcess(1);}
 wcopy(cmd,L"\"");wcat(cmd,edge);wcat(cmd,L"\" --app=http://127.0.0.1:47839/ --user-data-dir=\"");wcat(cmd,profile);wcat(cmd,L"\" --no-first-run --no-default-browser-check --disable-background-mode --disable-sync --window-size=1100,850");
 *(U32*)startup=104;
 H job=CreateJobObjectW(N,N);*(U32*)(jobinfo+16)=0x2000; /* kill only this app's browser tree on close */
 int jobOK=job&&SetInformationJobObject(job,9,jobinfo,144);
 if(!CreateProcessW(edge,cmd,N,N,0,4,N,N,startup,procinfo)){
 msg(L"無法啟動瀏覽器視窗。");closesocket(s);WSACleanup();ExitProcess(1);}
 H pr=*(H*)procinfo,th=*(H*)(procinfo+8);
 if(jobOK)jobOK=AssignProcessToJobObject(job,pr);
 ResumeThread(th);CloseHandle(th);
 int quit=0;while(!quit&&WaitForSingleObject(pr,0)==258){
 fds set;zero(&set,sizeof(set));set.count=1;set.sockets[0]=s;tv t={0,250000};
 int r=select(0,&set,N,N,&t);
 if(r>0){U64 c=accept(s,N,N);if(c!=BAD){quit=handle(c);closesocket(c);}}
 else if(r<0)break;
 }
 closesocket(s);WSACleanup();if(quit){Sleep(150);if(!jobOK)TerminateProcess(pr,0);}
 if(job)CloseHandle(job);CloseHandle(pr);ExitProcess(0);
}
