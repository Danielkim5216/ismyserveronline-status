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

bool ismyserverOnline(string serverAddr, string serverPort) {
  // is Server is Online?
  FILE *cmdInput;
  char buf[128] = {
      0,
  };
  char pingcommandChar[256]; // buf 128 to 256
  bool isserverOnline = false;
  // string pingCommand = "ping -c 2 "; // use ping command (port check X) e.g.
  // ping 127.100.23.2
  string netcatCommand = "nc -zv "; // use NetCat command (port check V) e.g. nc
                                    // -vz 127.100.23.2 80

  // pingCommand += serverAddr;
  // strcpy(pingcommandChar, pingCommand.c_str());
  netcatCommand += serverAddr;
  netcatCommand += " ";
  netcatCommand += serverPort;
  netcatCommand += " 2>&1";
  // cout << "\n" << "netcatCommand" << netcatCommand << "\n";
  strcpy(pingcommandChar, netcatCommand.c_str());
  cmdInput = popen(pingcommandChar, "r");
  // cout << "\n" << "buf: " << buf;

  if (cmdInput != NULL) {
    bool success = false;
    while (fgets(buf, sizeof(buf), cmdInput) != NULL) {
      // if (strstr(buf, "Destination") != NULL ||
      //     strstr(buf, "Request") != NULL) {
      if (strstr(buf, "succeeded!") != NULL) {
        success = true;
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
  string serverAddr_str, serverName, line, serverPort;
  ifstream serverlistFile(SL_PATH);
  if (serverlistFile.is_open()) {
    while (getline(serverlistFile, line)) {
      // cout << serverAddr_str << endl;
      istringstream stream(line);
      stream >> serverName >> serverAddr_str >> serverPort;
      if (serverPort.empty()) {
        serverPort = "80"; // if serverPort is NULL, default port 80
      }
      bool serverStatus = ismyserverOnline(serverAddr_str, serverPort);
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