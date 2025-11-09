/*

is My Server Online
v0.0.1

serverList.txt를 생성할것
i.g., serverList.txt

google www.google.com
localhost 192.168.0.2

*/

#include <cstdio>
#include <cstring>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;
#define LOGO_PATH                                                              \
  "/config/workspace/ismyserveronline/logo.txt" // 반드시 serverList.txt를
                                                // 생성한 후 logo.txt와
                                                // serverList.txt의 경로를
                                                // 적을것.
#define SL_PATH                                                                \
  "/config/workspace/ismyserveronline/serverList.txt" // 예시
                                                      // path

void printLogo() {
  char printLogo[256];
  FILE *rfp;
  rfp = fopen(LOGO_PATH, "rt");
  // system("mode con cols = 130");
  while (fgets(printLogo, 255, rfp) != NULL) {
    cout << printLogo;
  }
  puts("");
  cout << endl;
  fclose(rfp);
}

bool ismyserverOnline(string serverAddr) {
  // is Server is Online?
  FILE *cmdInput;
  char buf[128] = {
      0,
  };
  char pingcommandChar[128];
  bool isserverOnline = false;
  string pingCommand = "ping -c 2 "; // i.g.,  ping 127.100.23.2
  pingCommand += serverAddr;
  strcpy(pingcommandChar, pingCommand.c_str());
  cmdInput = popen(pingcommandChar, "r");

  // 이렇게 하면 Destination 못잡아서 true만 나옴
  // if (cmdInput != NULL) {
  //   int buflineCnt = 0;
  //   while (fgets(buf, 128, cmdInput) != NULL) {
  //     buflineCnt++;
  //   }
  //   if (buflineCnt > 0) {
  //     isserverOnline = true;
  //   } else {
  //     isserverOnline = false;
  //   }
  // }
  if (cmdInput != NULL) {
    bool success = true;
    while (fgets(buf, sizeof(buf), cmdInput) != NULL) {
      if (strstr(buf, "Destination") != NULL ||
          strstr(buf, "Request") != NULL) {
        success = false;
        break;
      }
    }
    if (success) {
      isserverOnline = true;
    } else {
      isserverOnline = false;
    }
  }
  pclose(cmdInput);
  return isserverOnline;
}

void readserverList() {
  // sereverList.txt Open
  int serverTotal = 0, serverDown = 0,
      serverUp = 0; // 등록된 서버 , 온라인 , 오프라인 확인
  string serverAddr_str, serverName, line;
  ifstream serverlistFile(SL_PATH);
  if (serverlistFile.is_open()) {
    while (getline(serverlistFile, line)) {
      // cout << serverAddr_str << endl;
      istringstream stream(line);
      stream >> serverName >> serverAddr_str;
      bool serverStatus = ismyserverOnline(serverAddr_str);
      // cout << "\n";
      serverTotal++;
      if (serverStatus == true) {
        cout << serverName << " | " << serverAddr_str << " [ONLINE]" << "\n";
        serverUp++;
      } else {
        cout << serverName << " | " << serverAddr_str << " [OFFLINE]" << "\n";
        serverDown++;
      }
    }
    cout << "\n[" << serverTotal << "]개의 서버중 온라인[" << serverUp
         << "] 오프라인[" << serverDown << "]";
    serverlistFile.close();
  } else {
    cerr << "[ERROR!] Cannot Open serverList.txt";
  }
}

int main() {
  printLogo(); // 로고 출력 (제거 가능)
  readserverList();
}