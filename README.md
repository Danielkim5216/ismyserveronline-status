# IsMyServerOnline
![C++](https://img.shields.io/badge/GCC-13.3.0-007396?style=for-the-badge&logo=cplusplus&logoColor=white)
![Nvidia](https://img.shields.io/badge/use_only-Linux-orange?style=for-the-badge&logo=linux&logoColor=white)
> ## 개인 서버가 많은 ~~서버쟁이~~들을 위한 각 서버의 ONLINE/OFFLINE을 확인할 수 있는 툴 
개인 서버가 많아서 상태 확인하려고 일일이 ping 치면서 확인하는 수고를 덜기 위해 미리 등록된 서버의 ONLINE / OFFLINE을 확인할 수 있는 툴 입니다. `ping`명령어로 확인한 응답으로 ONLINE/OFFLINE을 판별합니다.
> [!TIP]
> 기본적으로 `ping` 명령어로 확인하기 때문에 사용하는 OS에 따라서 작동이 안될 수 있습니다. 
> 이 부분은 OS를 감지해서 작동할 수 있도록 수정할 예정입니다.
>
> (윈도우는 옵션을 안붙이면 기본적으로 32개 패킷을 전송. 
> 하지만 리눅스는 계속 전송, 때문에 -c [횟수]로 지정한 횟수만큼 핑을 전송하게 옵션을 붙여야함)

> [!WARNING] 
> IP 주소에 ICMP 메시지를 보내 해당 호스트가 네트워크상에 응답하는지 확인하는 `ping` 명령어로 확인하기 때문에 웹사이트의 작동여부는 확인할 수 없습니다. (예를들어 시놀로지 DDNS) 때문에 이 문제는 curl로 해결할 예정입니다.


## How to use
먼저 `serverList.txt`파일을 만들고 PATH에 등록해줘야합니다. 여기서 `logo.txt`파일도 올바른 경로인지 다시한번 확인해주세요
```c
#define LOGO_PATH                                                              
  "/ismyserveronline/logo.txt" 
                                                            
#define SL_PATH                                                                
  "/ismyserveronline/serverList.txt"                                                 
```
경로를 확인했으면 `serverList.txt`파일에 자신의 서버 이름(별침)과 주소를 넣어줍니다.
아래는 `serverList.txt`파일 예시입니다.
```
google www.google.com
github www.github.com
localhost 192.168.0.25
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

