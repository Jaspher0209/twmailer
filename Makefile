all: twmailerServer twmailerClient


twmailerClient:
	g++ -g -o twmailer-client twmailerClient.cpp clientSocket.cpp mypw.cpp

twmailerServer:
	g++ -g -o twmailer-server twmailerServer.cpp serverSocket.cpp ldap_auth.cpp -lldap -llber

clean:
	rm -f twmailer-server twmailer-client