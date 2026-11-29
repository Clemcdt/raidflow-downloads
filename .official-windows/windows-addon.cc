#define NOMINMAX
#include <windows.h>
#include <dwmapi.h>
#include <node_api.h>
#include <algorithm>
#include <array>
#include <vector>
#include <string>
#include <cwctype>
namespace api {
#define FN(n) decltype(&n) n;
FN(napi_get_cb_info) FN(napi_get_value_string_utf8) FN(napi_get_value_bool) FN(napi_create_string_utf8) FN(napi_get_boolean) FN(napi_create_function) FN(napi_set_named_property) FN(napi_throw_error)
#undef FN
bool init(){auto h=GetModuleHandleW(nullptr);
#define LOAD(n) n=reinterpret_cast<decltype(n)>(GetProcAddress(h,#n));if(!n)return false;
LOAD(napi_get_cb_info) LOAD(napi_get_value_string_utf8) LOAD(napi_get_value_bool) LOAD(napi_create_string_utf8) LOAD(napi_get_boolean) LOAD(napi_create_function) LOAD(napi_set_named_property) LOAD(napi_throw_error)
#undef LOAD
return true;}}
static HWND handle(napi_env env,napi_value value){char s[32]={};size_t n=0;if(value)api::napi_get_value_string_utf8(env,value,s,sizeof(s),&n);return (HWND)(uintptr_t)_strtoui64(s,nullptr,10);}
static bool border(int c){int r=c>>16&255,g=c>>8&255,b=c&255;return std::min({r,g,b})>=150&&std::max({r,g,b})-std::min({r,g,b})<50;}
static bool colored(int c){int r=c>>16&255,g=c>>8&255,b=c&255;return std::max({r,g,b})-std::min({r,g,b})>=25;}
static int bucket(int c){return ((c>>19&31)<<10)|((c>>11&31)<<5)|(c>>3&31);}
static bool detect(const std::vector<int>& p,int w,int h,int gw,int gh){
 int span=std::max(30,int(gh*.105)),step=std::max(1,gw/960);
 for(int x=int(gw*.075);x<=std::min(w-2,int(gw*.19));x+=step)for(int y=std::max(1,int(gh*.018));y<=std::min(h-span-1,int(gh*.065));y+=std::max(2,step*2)){
  int hits=0;for(int i=0;i<14;i++){int yy=y+i*span/14;if(border(p[yy*w+x])||border(p[yy*w+x-1])||border(p[yy*w+x+1]))hits++;}
  if(hits<13)continue;int n=0,c=0,sx=std::max(24,int(gw*.065));for(int a=1;a<=5;a++)for(int b=1;b<=5;b++){int xx=x-a*sx/6,yy=y+b*span/6;if(xx>=0&&yy<h){n++;if(colored(p[yy*w+xx]))c++;}}if(n>=20&&c*100>=n*45)return true;
 }
 std::array<int,32768> hist={};int n=0,c=0,same=0;
 for(int y=int(gh*.04);y<std::min(h-1,int(gh*.155));y+=std::max(2,gh/100))for(int x=int(gw*.025);x<std::min(w-1,int(gw*.105));x+=std::max(2,gw/160)){int v=p[y*w+x];hist[bucket(v)]++;n++;if(colored(v))c++;if(x+2<w&&bucket(v)==bucket(p[y*w+x+2]))same++;}
 if(n<40||c*100<n*55||same*100<n*72)return false;std::array<int,4> top={};for(int v:hist)for(int i=0;i<4;i++)if(v>top[i]){for(int j=3;j>i;j--)top[j]=top[j-1];top[i]=v;break;}
 if(top[0]*100<n*24||(top[0]+top[1]+top[2]+top[3])*100<n*58)return false;
 int dx=std::max(2,gw/384);for(int x=int(gw*.095);x<std::min(w-dx,int(gw*.165));x++){int n=0,d=0,s=0;for(int y=int(gh*.035);y<std::min(h-1,int(gh*.16));y+=std::max(3,gh/100)){n++;if(bucket(p[y*w+x-dx])!=bucket(p[y*w+x+dx]))d++;if(bucket(p[y*w+x-dx])==bucket(p[y*w+x-dx-2]))s++;}if(n>=10&&d*100>=n*85&&s*100>=n*80)return true;}return false;
}
static bool mapVisible(HWND hwnd){auto prior=SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);RECT r={};POINT pt={};bool visible=false;
 if(GetClientRect(hwnd,&r)&&ClientToScreen(hwnd,&pt)&&r.right>=480&&r.bottom>=320){int w=int(r.right*.22),h=int(r.bottom*.25);HDC screen=GetDC(nullptr),dc=CreateCompatibleDC(screen);BITMAPINFO info={};info.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);info.bmiHeader.biWidth=w;info.bmiHeader.biHeight=-h;info.bmiHeader.biPlanes=1;info.bmiHeader.biBitCount=32;info.bmiHeader.biCompression=BI_RGB;void* bits=nullptr;auto bitmap=CreateDIBSection(screen,&info,DIB_RGB_COLORS,&bits,nullptr,0);if(bitmap){auto old=SelectObject(dc,bitmap);if(BitBlt(dc,0,0,w,h,screen,pt.x,pt.y,SRCCOPY|CAPTUREBLT)){auto p=(int*)bits;visible=detect(std::vector<int>(p,p+w*h),w,h,r.right,r.bottom);}SelectObject(dc,old);DeleteObject(bitmap);}DeleteDC(dc);ReleaseDC(nullptr,screen);}
 if(prior)SetThreadDpiAwarenessContext(prior);return visible;}
static std::string foreground(HWND main,HWND overlay){auto h=GetForegroundWindow();if(h==overlay&&h)return "overlay";if(h==main&&h)return "companion";DWORD pid=0;GetWindowThreadProcessId(h,&pid);if(pid==GetCurrentProcessId())return "companion";
 wchar_t path[32768]={},title[512]={},cls[128]={};DWORD len=32768;auto proc=OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION,FALSE,pid);if(proc){QueryFullProcessImageNameW(proc,0,path,&len);CloseHandle(proc);}GetWindowTextW(h,title,512);GetClassNameW(h,cls,128);std::wstring exe(path),caption(title);for(auto& x:exe)x=towlower(x);for(auto& x:caption)x=towlower(x);auto pos=exe.find_last_of(L"\\");auto name=exe.substr(pos==std::wstring::npos?0:pos+1);bool gameClass=wcscmp(cls,L"UnityWndClass")==0||wcscmp(cls,L"UnrealWindow")==0;return name==L"robrun.exe"||name==L"rob run.exe"||name==L"rob_run.exe"||name==L"robrun-win64-shipping.exe"||(gameClass&&(exe.find(L"\\steamapps\\common\\rob run\\")!=std::wstring::npos||caption.rfind(L"rob run",0)==0))?"game":"other";
}
static napi_value Foreground(napi_env env,napi_callback_info info){size_t n=2;napi_value a[2]={},out;api::napi_get_cb_info(env,info,&n,a,nullptr,nullptr);auto value=foreground(handle(env,a[0]),handle(env,a[1]));api::napi_create_string_utf8(env,value.c_str(),value.size(),&out);return out;}
static napi_value Menu(napi_env env,napi_callback_info){CURSORINFO c={sizeof(CURSORINFO)};bool cursor=GetCursorInfo(&c)&&(c.flags&CURSOR_SHOWING);bool show=!cursor||mapVisible(GetForegroundWindow());napi_value out;api::napi_get_boolean(env,show,&out);return out;}
static napi_value Glass(napi_env env,napi_callback_info info){size_t n=1;napi_value a[1]={},out;api::napi_get_cb_info(env,info,&n,a,nullptr,nullptr);auto h=handle(env,a[0]);if(IsWindow(h)){int zero=0;DwmSetWindowAttribute(h,38,&zero,sizeof(zero));}api::napi_get_boolean(env,true,&out);return out;}
static napi_value SelfTest(napi_env env,napi_callback_info){for(int gw:{960,1920,2560}){int gh=gw*9/16,w=int(gw*.22),h=int(gh*.25);std::vector<int> p(w*h,-13092808);if(detect(p,w,h,gw,gh)){api::napi_throw_error(env,nullptr,"Menu classifier rejected");return nullptr;}int left=int(gw*.021),right=int(gw*.132),top=int(gh*.028),bottom=int(gh*.21);for(int y=top;y<bottom;y++)for(int x=left;x<=right;x++)p[y*w+x]=x>=right-1?-1776673:-5339050;if(!detect(p,w,h,gw,gh)){api::napi_throw_error(env,nullptr,"Storage map classifier rejected");return nullptr;}}napi_value out;api::napi_get_boolean(env,true,&out);return out;}
extern "C" __declspec(dllexport) napi_value napi_register_module_v1(napi_env env,napi_value exports){if(!api::init())return nullptr;for(auto pair:{std::pair{"foreground",Foreground},std::pair{"menuAllowed",Menu},std::pair{"glassOff",Glass},std::pair{"selfTest",SelfTest}}){napi_value fn;api::napi_create_function(env,pair.first,NAPI_AUTO_LENGTH,pair.second,nullptr,&fn);api::napi_set_named_property(env,exports,pair.first,fn);}return exports;}
