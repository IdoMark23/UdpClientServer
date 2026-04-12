#define _CRT_SECURE_NO_WARNINGS
using namespace std;
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <iostream>
#pragma comment(lib, "Ws2_32.lib")
#include <winsock2.h> 
#include <string.h>
#include <vector>
#include <algorithm>
#include <string>



#define TIME_PORT	27015

void clientLoop(SOCKET* connSocket, sockaddr_in* server);
void displayMenu();
bool sendRequest(SOCKET* connSocket, sockaddr_in* server, char* sendBuff);
bool receiveAnswer(SOCKET* connSocket, char* recvBuff);
bool handleGetClientToServerDelayEstimation(SOCKET* connSocket, sockaddr_in* server, char* sendBuff, char* recvBuff);
bool handleMeasureRTT(SOCKET* connSocket, sockaddr_in* server, char* sendBuff, char* recvBuff);
bool getTimeInSpecificCity(SOCKET* connSocket, sockaddr_in* server, char* sendBuff, char* recvBuff);


void main()
{
	WSAData wsaData;
	if (NO_ERROR != WSAStartup(MAKEWORD(2, 2), &wsaData))
	{
		cout << "Time Client: Error at WSAStartup()\n";
		return;
	}

	SOCKET connSocket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
	if (INVALID_SOCKET == connSocket)
	{
		cout << "Time Client: Error at socket(): " << WSAGetLastError() << endl;
		WSACleanup();
		return;
	}

	sockaddr_in server;
	server.sin_family = AF_INET;
	server.sin_addr.s_addr = inet_addr("127.0.0.1");
	server.sin_port = htons(TIME_PORT);

	clientLoop(&connSocket, &server);
	closesocket(connSocket);
	system("pause");
}


void clientLoop(SOCKET* connSocket, sockaddr_in* server) {
	int bytesSent = 0;
	int bytesRecv = 0;
	char sendBuff[255];
	char recvBuff[255];
	int choice;
	bool stop = false;

	while (stop == false)
	{
		choice = -1;
		displayMenu();
		cin >> choice;
		if (choice < 1 || choice > 14)
		{
			cout << "invalid choice please try again" << endl;
			continue;
		}
		else if (choice == 14)
		{
			cout << "thank you for being a great client, byeee!" << endl;
			return;
		}

		switch (choice) {
		case 1:
			strcpy(sendBuff, "1");
			break;
		case 2:
			strcpy(sendBuff, "2");
			break;
		case 3:
			strcpy(sendBuff, "3");
			break;
		case 4:
			if(handleGetClientToServerDelayEstimation(connSocket, server, sendBuff, recvBuff) == false)
			{
				return;
			}
			continue;
		case 5:
			if(handleMeasureRTT(connSocket, server, sendBuff, recvBuff) == false)
			{
				return;
			}
			continue;
		case 6:
			strcpy(sendBuff, "6");
			break;
		case 7:
			strcpy(sendBuff, "7");
			break;
		case 8:
			strcpy(sendBuff, "8");
			break;
		case 9:
			strcpy(sendBuff, "9");
			break;
		case 10:
			strcpy(sendBuff, "10");
			break;
		case 11:
			strcpy(sendBuff, "11");
			break;
		case 12:
			if(getTimeInSpecificCity(connSocket, server, sendBuff, recvBuff) == false)
			{
				return;
			}
			break;
		case 13:
			strcpy(sendBuff, "13");
			break;
		}

		if (sendRequest(connSocket, server, sendBuff) == false)
		{
			return;
		}

		if (receiveAnswer(connSocket, recvBuff) == false)
		{
			return;
		}

	}
}
void displayMenu() {
	cout << endl;
	cout << "Time Client Menu:" << endl;
	cout << "1. GetTime" << endl;
	cout << "2. GetTimeWithoutDate" << endl;
	cout << "3. GetTimeSinceEpoch" << endl;
	cout << "4. GetClientToServerDelayEstimation" << endl;
	cout << "5. MeasureRTT" << endl;
	cout << "6. GetTimeWithoutDateOrSeconds" << endl;
	cout << "7. GetYear" << endl;
	cout << "8. GetMonthAndDay" << endl;
	cout << "9. GetSecondsSinceBeginningOfMonth" << endl;
	cout << "10. GetWeekOfYear" << endl;
	cout << "11. GetDaylightSavings" << endl;
	cout << "12. GetTimeWithoutDateInCity" << endl;
	cout << "13. MeasureTimeLap" << endl;
	cout << "14. Exit." << endl;
	cout << "Choose an option: ";
}
bool sendRequest(SOCKET* connSocket, sockaddr_in* server, char* sendBuff) {
	int bytesSent = 0;

	bytesSent = sendto(*connSocket, sendBuff, (int)strlen(sendBuff), 0, (const sockaddr*)server, sizeof(*server));

	if (SOCKET_ERROR == bytesSent)
	{
		cout << "Time Client: Error at sendto(): " << WSAGetLastError() << endl;
		closesocket(*connSocket);
		WSACleanup();
		return false;
	}

	cout << "Time Client: Sent: " << bytesSent << "/" << strlen(sendBuff) << " bytes of \"" << sendBuff << "\" message.\n";

	return true;
}
bool receiveAnswer(SOCKET* connSocket, char* recvBuff) {
	int bytesRecv = 0;

	bytesRecv = recv(*connSocket, recvBuff, 255, 0);

	if (SOCKET_ERROR == bytesRecv)
	{
		cout << "Time Client: Error at recv(): " << WSAGetLastError() << endl;
		closesocket(*connSocket);
		WSACleanup();
		return false;
	}

	recvBuff[bytesRecv] = '\0';
	cout << "Time Client: Received: " << bytesRecv << " bytes of \"" << recvBuff << "\" message.\n";

	return true;
}
bool handleGetClientToServerDelayEstimation(SOCKET* connSocket, sockaddr_in* server, char* sendBuff, char* recvBuff)
{
	const int N = 100;
	double delays[N];
	strcpy(sendBuff, "4");

	for (int i = 0; i < N; ++i) {
		if (!sendRequest(connSocket, server, sendBuff)) return false;
	}

	for (int i = 0; i < N; ++i) {
		if (!receiveAnswer(connSocket, recvBuff)) return false;
		delays[i] = atof(recvBuff);   //cast to double
	}

	std::sort(delays, delays + N);

	double totalDelay = 0.0;
	for (int i = 1; i < N; ++i) {
		totalDelay += (delays[i] - delays[i - 1]);
	}

	double answer = totalDelay / (N - 1);
	cout << "The client to server delay estimated time is: " << answer << " ms" << endl;

	return true;
}
bool handleMeasureRTT(SOCKET* connSocket, sockaddr_in* server, char* sendBuff, char* recvBuff) {
	const int N = 100;
	double totalDelay = 0;
	strcpy(sendBuff, "5");

	for (int i = 0; i < N; ++i) {
		double reqTime = GetTickCount();

		if (sendRequest(connSocket, server, sendBuff) == false) return false;
		if (receiveAnswer(connSocket, recvBuff) == false) return false;

		double recTime = GetTickCount();
		double currDelay = (recTime - reqTime);
		totalDelay += currDelay;
	}

	double answer = totalDelay / N;
	cout << "The RTT time is: " << answer << " ms" << endl;
	return true;
}
bool getTimeInSpecificCity(SOCKET* connSocket, sockaddr_in* server, char* sendBuff, char* recvBuff)
{
	vector<string> supportedCities = { "Doha", "Prague", "New York", "Berlin" };

	cout << "Available cities(key sensitive):" << endl;
	for (auto& city : supportedCities) {
		cout << "- " << city << endl;
	}
	cout << "Or enter another city (will return UTC): ";

	string cityChoice;
	cin.ignore();              
	getline(cin, cityChoice);

	string request = string("12 ") + cityChoice;
	strcpy(sendBuff, request.c_str());

	return true;
}




