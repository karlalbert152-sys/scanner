#include <iostream>
#include <filesystem>
#include <vector>
#include <string>
#include <fstream>
#include <cstdlib>
struct App{
	std::string name;
 std::string exec;
};

std::vector<App> scan_application(){
	std::vector<App> apps;
	std::string path = "/usr/share/applications";
	for(const auto &entry :std::filesystem::directory_iterator(path)){
		if(entry.path().extension()==".desktop"){
			std::ifstream file(entry.path());
			std::string line;
			App currentApp;
			//ici ,if faudrait normalement parser le fichier .desktop
			 while(std::getline(file,line)){
				if(line.substr(0,5)=="Name=")
					currentApp.name = line.substr(5);
				if(line.substr(0,5)=="exec=")
					currentApp.exec = line.substr(5);



			 }

				
			

			//pour instant, on recupere juste le nom du fichier
			if(!currentApp.name.empty()){
			           //apps.push_back({entry.path().stem().string,entry.path().string()})
				  apps.push_back(currentApp);
			}

		}

	}

	

	return apps;

}

int main(){

	std::vector<App> myApps = scan_application();

	for (const auto& app:myApps){
		std::cout <<"Application :"<< app.name << "|commande : "<< app.exec <<std::endl;

		const char* commande = app.exec.c_str();
		std::system(commande);

		std::cin.get();

	}


	
	return 0;

}
