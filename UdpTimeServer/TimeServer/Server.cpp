#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
using namespace std;
#pragma comment(lib, "Ws2_32.lib")
#include <winsock2.h>
#include <string.h>
#include <time.h>
#include <string>

#define TIME_PORT	27015

void startServerLoop(SOCKET* m_socket, sockaddr* client_addr, int client_addr_len);
bool receiveRequest(SOCKET* m_socket, char* recvBuff, sockaddr* client_addr, int client_addr_len);
bool sendAnswer(SOCKET* m_socket, char* sendBuff, sockaddr* client_addr, int client_addr_len);
void getTime(char* sendBuff);
void getTimeWithoutDate(char* sendBuff);
void getSecondsSinceEpoch(char* sendBuff);
void _getTickCount(char* sendBuff, char* recvBuff);
void getTimeWithoutDateAndSeconds(char* sendBuff);
void getYear(char* sendBuff);
void getMonthAndDay(char* sendBuff);
void getSecondsPassedSinceMonthBeginning(char* sendBuff);
void getWeekNumberForYear(char* sendBuff);
void getDaylightSavings(char* sendBuff);
void getTimeForCity(char* recvBuff, char* sendBuff);
void measureTimeLap(char* sendBuff);

void main()
{
	cout << "Starting server.." << endl;
	WSAData wsaData;

	if (NO_ERROR != WSAStartup(MAKEWORD(2, 2), &wsaData))
	{
		cout << "Time Server: Error at WSAStartup()\n";
		return;
	}

	SOCKET m_socket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);

	if (INVALID_SOCKET == m_socket)
	{
		cout << "Time Server: Error at socket(): " << WSAGetLastError() << endl;
		WSACleanup();
		return;
	}

	sockaddr_in serverService;
	serverService.sin_family = AF_INET;
	serverService.sin_addr.s_addr = INADDR_ANY;	//inet_addr("127.0.0.1");
	serverService.sin_port = htons(TIME_PORT);

	if (SOCKET_ERROR == bind(m_socket, (SOCKADDR*)&serverService, sizeof(serverService)))
	{
		cout << "Time Server: Error at bind(): " << WSAGetLastError() << endl;
		closesocket(m_socket);
		WSACleanup();
		return;
	}

	sockaddr client_addr;
	int client_addr_len = sizeof(client_addr);

	startServerLoop(&m_socket, &client_addr, client_addr_len);
}

void startServerLoop(SOCKET* m_socket, sockaddr* client_addr, int client_addr_len) {
	int bytesSent = 0;
	int bytesRecv = 0;
	char sendBuff[255];
	char recvBuff[255];

	cout << "Time Server: Wait for clients' requests." << endl;

	while (true)
	{
		cout << endl;

		if (receiveRequest(m_socket, recvBuff, client_addr, client_addr_len) == false)
		{
			return;
		}

		std::string receivedMessage(recvBuff);

		if (receivedMessage == "1")
		{
			getTime(sendBuff);
		}
		else if (receivedMessage == "2")
		{
			getTimeWithoutDate(sendBuff);
		}
		else if (receivedMessage == "3") 
		{
			getSecondsSinceEpoch(sendBuff);
		}
		else if (receivedMessage == "4")
		{
			_getTickCount(sendBuff, recvBuff);
		}
		else if (receivedMessage == "5")
		{
			_getTickCount(sendBuff, recvBuff);
		}
		else if (receivedMessage == "6")
		{
			getTimeWithoutDateAndSeconds(sendBuff);
		}
		else if (receivedMessage == "7")
		{
			getYear(sendBuff);
		}
		else if (receivedMessage == "8")
		{
			getMonthAndDay(sendBuff);
		}
		else if (receivedMessage == "9")
		{
			getSecondsPassedSinceMonthBeginning(sendBuff);
		}
		else if (receivedMessage == "10")
		{
			getWeekNumberForYear(sendBuff);
		}
		else if (receivedMessage == "11")
		{
			getDaylightSavings(sendBuff);
		}
		else if (receivedMessage.rfind("12", 0) == 0) // start with "12"
		{
			getTimeForCity(recvBuff, sendBuff);
		}
		else if (receivedMessage == "13")
		{
			measureTimeLap(sendBuff);
		}

		if (sendAnswer(m_socket, sendBuff, client_addr, client_addr_len) == false) {
			return;
		}
	}

	cout << "Time Server: Closing Connection.\n";

	closesocket(*m_socket);
	WSACleanup();
}
bool receiveRequest(SOCKET* m_socket, char* recvBuff, sockaddr* client_addr, int client_addr_len) {
	int bytesRecv = 0;

	bytesRecv = recvfrom(*m_socket, recvBuff, 255, 0, client_addr, &client_addr_len);

	if (SOCKET_ERROR == bytesRecv)
	{
		cout << "Time Server: Error at recvfrom(): " << WSAGetLastError() << endl;
		closesocket(*m_socket);
		WSACleanup();

		return false;
	}

	recvBuff[bytesRecv] = '\0';
	cout << "Time Server: Received: " << bytesRecv << " bytes of \"" << recvBuff << "\" message.\n";

	return true;
}
bool sendAnswer(SOCKET* m_socket, char* sendBuff, sockaddr* client_addr, int client_addr_len) {
	int bytesSent = 0;

	bytesSent = sendto(*m_socket, sendBuff, (int)strlen(sendBuff), 0, (const sockaddr*)client_addr, client_addr_len);

	if (SOCKET_ERROR == bytesSent)
	{
		cout << "Time Server: Error at sendto(): " << WSAGetLastError() << endl;
		closesocket(*m_socket);
		WSACleanup();

		return false;
	}

	cout << "Time Server: Sent: " << bytesSent << "\\" << strlen(sendBuff) << " bytes of \"" << sendBuff << "\" message.\n";

	return true;
}
void getTime(char* sendBuff) {
	
	time_t timer;
	time(&timer);

	snprintf(sendBuff, 255, ctime(&timer));
}
void getTimeWithoutDate(char* sendBuff) {
	
	time_t timer;
	tm lTime;

	time(&timer);
	localtime_s(&lTime, &timer);
	snprintf(sendBuff, 255, "%02d:%02d:%02d", lTime.tm_hour, lTime.tm_min, lTime.tm_sec);
}
void getSecondsSinceEpoch(char* sendBuff) {
	
	time_t timer;

	time(&timer);
	snprintf(sendBuff, 255, "%lld", timer);
}
void _getTickCount(char* sendBuff, char* recvBuff) {
	
	int tickCount = GetTickCount();
	
	snprintf(sendBuff, 255, "%d", tickCount);
}
void getTimeWithoutDateAndSeconds(char* sendBuff) {
	time_t timer;
	tm lTime;

	time(&timer);
	localtime_s(&lTime, &timer);
	snprintf(sendBuff, 255, "%02d:%02d", lTime.tm_hour, lTime.tm_min);
}
void getYear(char* sendBuff) {
	time_t timer;
	tm lTime;

	time(&timer);
	localtime_s(&lTime, &timer);
	snprintf(sendBuff, 255, "%d", lTime.tm_year + 1900);
}
void getMonthAndDay(char* sendBuff) {
	time_t timer;
	tm lTime;

	time(&timer);
	localtime_s(&lTime, &timer);
	snprintf(sendBuff, 255, "%02d/%02d", lTime.tm_mday, lTime.tm_mon + 1);
}
void getSecondsPassedSinceMonthBeginning(char* sendBuff) {
	time_t timer;
	tm lTime;

	time(&timer);
	localtime_s(&lTime, &timer);

	int secondsPassed = ((lTime.tm_mday - 1) * 24 * 60 * 60) + (lTime.tm_hour * 60 * 60) + (lTime.tm_min * 60) + lTime.tm_sec;

	snprintf(sendBuff, 255, "%d", secondsPassed);
}
void getWeekNumberForYear(char* sendBuff) {
	time_t timer;
	tm lTime;

	time(&timer);
	localtime_s(&lTime, &timer);

	int weeksPassed = lTime.tm_yday / 7;

	snprintf(sendBuff, 255, "%d", weeksPassed);
}
void getDaylightSavings(char* sendBuff) {
	time_t timer;
	tm lTime;

	time(&timer);
	localtime_s(&lTime, &timer);

	snprintf(sendBuff, 255, "%d", lTime.tm_isdst);
}
void getTimeForCity(char* recvBuff, char* sendBuff) {
	time_t timer;
	tm UTCTime;

	time(&timer);
	gmtime_s(&UTCTime, &timer);

	int hourOffset = 0;

	char* city = strchr(recvBuff, ' ');
	if (city != NULL) {
		city++; 
	}
	else {
		city = recvBuff; 
	}

	if (strcmp(city, "Doha") == 0) {
		hourOffset = 3;
	}
	else if (strcmp(city, "Prague") == 0) {
		hourOffset = 2;
	}
	else if (strcmp(city, "New York") == 0) {
		hourOffset = -4;
	}
	else if (strcmp(city, "Berlin") == 0) {
		hourOffset = 2;
	}
	else {
		snprintf(sendBuff, 255,
			"City not supported.\nUTC time: %02d:%02d:%02d",
			UTCTime.tm_hour, UTCTime.tm_min, UTCTime.tm_sec);
		return;
	}

	int cityHour = UTCTime.tm_hour + hourOffset;
	cityHour = (cityHour % 24 + 24) % 24;

	snprintf(sendBuff, 255, "Time in %s is: %02d:%02d:%02d", city, cityHour, UTCTime.tm_min, UTCTime.tm_sec);
}
void measureTimeLap(char* sendBuff) {
	static time_t startTime = 0;

	time_t currentTime = time(nullptr);

	if (startTime == 0 || difftime(currentTime, startTime) > 180) {

		startTime = currentTime;
		strcpy(sendBuff, "Measurement started. Send another request to measure the time lap.");
	}
	else {
		double elapsedSeconds = difftime(currentTime, startTime);
		sprintf(sendBuff, "Time lap: %.4f seconds.", elapsedSeconds);
		startTime = 0;
	}
}