objects = main.o Control.o View.o Conservation.o Entity.o List.o Sighting.o Researcher.o Station.o Location.o SkipList.o

all: wildlife_conservation

wildlife_conservation: $(objects)
	g++ -o wildlife_conservation $(objects) 

main.o: main.cc Control.h 
	g++ -c main.cc 

Control.o: Control.h Control.cc
	g++ -c Control.cc
	
View.o: View.cc View.h
	g++ -c View.cc
	
Conservation.o: Conservation.cc Conservation.h
	g++ -c Conservation.cc

Entity.o: Entity.cc Entity.h
	g++ -c Entity.cc

List.o: List.h List.cc
	g++ -c List.cc

Sighting.o: Sighting.h Sighting.cc
	g++ -c Sighting.cc
	
Researcher.o: Researcher.cc Researcher.h Entity.h
	g++ -c Researcher.cc 

Station.o: Station.cc Station.h 
	g++ -c Station.cc

Location.o: Location.cc Location.h
	g++ -c Location.cc

SkipList.o: SkipList.cc SkipList.h
	g++ -c SkipList.cc

clean:
	rm -f wildlife_conservation test *.o