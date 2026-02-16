# IsMyServerOnline
![C++](https://img.shields.io/badge/GCC-13.3.0-007396?style=for-the-badge&logo=cplusplus&logoColor=white)
![Nvidia](https://img.shields.io/badge/use_only-Linux-orange?style=for-the-badge&logo=linux&logoColor=white)
![GitHub release](https://img.shields.io/github/release/Danielkim5216/ismyserveronline-status?style=for-the-badge&color=00bfff)
> ## 각 서버의 ONLINE/OFFLINE을 확인할 수 있는 툴 
미리 등록된 서버의 ONLINE / OFFLINE을 확인할 수 있는 툴 입니다.
> [!WARNING] 
>  `netcat`으로 확인하기 때문에 사용하는 OS에 따라서 작동이 안될 수 있습니다. 
> 이 부분은 OS를 감지해서 작동할 수 있도록 수정할 예정입니다.

## How to use
먼저 `serverList.txt`파일을 만들고 PATH에 등록해줘야합니다. 여기서 `logo.txt`파일도 올바른 경로인지 다시한번 확인해주세요
```c
#define LOGO_PATH                                                              
  "/ismyserveronline/logo.txt" 
                                                            
#define SL_PATH                                                                
  "/ismyserveronline/serverList.txt"                                                 
```
경로를 확인했으면 `serverList.txt`파일에 자신의 서버 이름(별침)과 주소를 넣어줍니다.
추가로 포트도 넣어줄 수 있습니다.
아래는 `serverList.txt`파일 예시입니다.
```
google www.google.com
github www.github.com
localhost 192.168.0.25
Synology mynas.synology.com 443
```
`core.cpp`파일을 컴파일한 후 `./core`로 실행시키면 `serverList.txt`에서 불러온 서버들의 상태를 보여줍니다. 
```
_____       ______  ___                                                                               
___(_)_________   |/  /____  __                                                                       
__  /__  ___/_  /|_/ /__  / / /                                                                       
_  / _(__  )_  /  / / _  /_/ /                                                                        
/_/  /____/ /_/  /_/  _\__, /                                                                         
                      /____/                                                                          
___________________________    __________________     ____________   ___________________   ___________
__  ___/__  ____/__  __ \_ |  / /__  ____/__  __ \    __  __ \__  | / /__  /____  _/__  | / /__  ____/
_____ \__  __/  __  /_/ /_ | / /__  __/  __  /_/ /    _  / / /_   |/ /__  /  __  / __   |/ /__  __/   
____/ /_  /___  _  _, _/__ |/ / _  /___  _  _, _/     / /_/ /_  /|  / _  /____/ /  _  /|  / _  /___   
/____/ /_____/  /_/ |_| _____/  /_____/  /_/ |_|      \____/ /_/ |_/  /_____/___/  /_/ |_/  /_____/   

google | www.google.com [ONLINE]
github | www.github.com [ONLINE]
localhost | 192.168.0.25 [OFFLINE]

[3]개의 서버중 온라인[2] 오프라인[1]
```
> [!TIP] 
> 아스키 아트를 제거하면 깔끔하게 정보만 확인할 수 있습니다.
> 아스키 아트가 거슬린다면 `main`함수에 `printLogo()`를 제거하시면 됩니다.
```c
int main() {
  printLogo(); // 로고 출력 (제거 가능)
  readserverList();
}
```
```
google | www.google.com [ONLINE]
github | www.github.com [ONLINE]
localhost | 192.168.0.25 [OFFLINE]

[3]개의 서버중 온라인[2] 오프라인[1]
```
## Fix
ping에서 netcat으로 바꿈.

nc -zv 명령어의 출력이 stderr로 나가는데, popen()으로 stdout만 읽고 있었음. nc -zv의 모든 출력(성공/실패 메시지)은 stderr로 출력되어 정상적으로 읽기 불가능.
stderr를 stdout으로 리다이렉트하는걸로 해결 완료.