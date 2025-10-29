all: twmailerServer twmailerClient

twmailerClient: 
	g++ -o twmailer-client twmailerClient.cpp  clientSocket.cpp


twmailerServer: 
	g++ -o twmailer-server twmailerServer.cpp serverSocket.cpp

clean:
	rm -f twmailer-server twmailer-client