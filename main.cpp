//Playlist Linked List: Muhammad Abdul Alaam
//Search as typed Trie: Muhammad Abdul Alaam
//main() : Muhammad Abdul Alaam
//Playback Queue: Rahim Nawab
//History Stack: Rahim Nawab
//Merge Sort: Rahim Nawab
#include <iostream>
#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"//handles playing audio
#include <string>//folder path string fixing
#include <algorithm>//for remove() to cleanup filename
#include <filesystem>//access music folder
#include <vector>//ONLY FOR INITIALLY storing folder filenames, then array is used
#include <thread>//thread and chrono are both just to give processor small breaks while playing song to not max usage
#include <chrono>
#include <fstream>//file handling of saved folderpath name
#include <conio.h>//getch() for reading keypress 
namespace fs= std::filesystem;
using namespace std;




/*NOTES VVVVVVV
1.change all back options to esc to keep ui consistent
*/

// HISTORY STACK: 25K-3045 Rahim Nawab

#define MAX_HISTORY 100

class HistoryStack {
private:
    string history[MAX_HISTORY];
    int top;

public:
    HistoryStack() {
        top = -1;
    }

    bool isEmpty() {
        return top == -1;
    }

    void push(string song) {
        if (top == MAX_HISTORY - 1) {
            cout << "History Stack is full " << endl;
            return;
        }

        top++;
        history[top] = song;
    }

    void pop() {
        if (isEmpty()) {
            cout << "History is empty " << endl;
            return;
        }

        cout << "Removed: " << history[top] << endl;
        top--;
    }

    void peek() {
        if (isEmpty()) {
            cout << "History is empty " << endl;
            return;
        }

        cout << "Most recently played: " << history[top] << endl;
    }

    void display() {
        if (isEmpty()) {
            cout << "No songs have been played " << endl;
            return;
        }

        cout << "Playback History: " << endl;

        for (int i = top; i >= 0; i--) {
            cout << history[i] << endl;
        }
    }
};

HistoryStack playbackHistory;

//HISTORY STACK END



//NON DATA STRUCTURE FUNCTIONS START: 25K-3067 Muhammad Abdul Alaam
void clearScreen() {
    std::cout << "\033[2J\033[1;1H";
}





void directPlay(string folder, string FileNamesArray[], int nfiles, ma_engine* engine){//choice=1 (play a song directly)
	cout<<"All Songs:"<<endl<<endl;//list song s
	for (int i=0; i<nfiles; i++){
		cout<<i+1<<"-"<<FileNamesArray[i]<<endl;
	}
	cout<<endl;
	int songchoice;//select song to play from lisr
	cout<<"Enter number of song to play it: "<<endl;
	cin>>songchoice;
	getchar();//remov \n leftover from cin
	if (songchoice<1||songchoice>nfiles){
		cout<<"Song index invalid."<<endl;
		std::this_thread::sleep_for(std::chrono::seconds(2));
		return;
	}
	string filename= FileNamesArray[songchoice-1];
	string filepath = folder +"/"+filename; //make full path
	ma_sound sound;
    ma_result result = ma_sound_init_from_file(engine, filepath.c_str(), 0, NULL, NULL, &sound);
    if (result != MA_SUCCESS) {
        return;
    }
    ma_sound_start(&sound);
    playbackHistory.push(filename);//<-----------------------------------------------------------------------STACK DATA STRUCTURE
    bool currentlyPlaying= true;
    clearScreen();
    cout << "Playing '"+filename+"'"<<endl;
	cout<<"Press spacebar to pause/resume"<<endl;
	cout<<"Press ESC to stop playing"<<endl;
	while(!ma_sound_at_end(&sound)){
    	this_thread::sleep_for(chrono::milliseconds(50)); //pause processing for small breaks or cpu will be burdened
    	if (kbhit()){
    		char keypress= _getch();
    		if (keypress==' '){
    			if (currentlyPlaying){
    				ma_sound_stop(&sound);
    				currentlyPlaying=false;
				}else{
					ma_sound_start(&sound);
					currentlyPlaying=true;
				}	
			}else if(keypress==(char)27){
				break;
			}
		}
		
	}
	ma_sound_uninit(&sound);
	
}

string getFolderPath(){
	clearScreen();
	//FOLDER INITIALILIZING START
	string folder; //store folder path
	do{
		cout<<"Enter Music Folder Path:"<<endl;
		getline(cin, folder);
		folder.erase(remove(folder.begin(), folder.end(), '"'), folder.end());//get rid of quotes when copypasting path
	    if (!fs::exists(folder)||!fs::is_directory(folder)){//folder not exist/folder is not folder
    		cout<<"Invalid or does not exit"<<endl;
		}
	}while(!fs::exists(folder)||!fs::is_directory(folder));
	return folder;
}

string saveFolder(){
	string folder= getFolderPath();
	ofstream FolderPathTxt("MusicFolderPath.txt");
	if (FolderPathTxt.is_open()){
		FolderPathTxt << folder;
		FolderPathTxt.close();
		cout<<"Folder path saved"<<endl;
		FolderPathTxt.close();
	}else{
		cout<<"Folder path failed to save"<<endl;
	}
	return folder;
}

string checkFolderSaved(){//if at start of program, cant find folder path previously saved ask for path and save. If found return saved path
	ifstream FolderPathTxt("MusicFolderPath.txt");
	string folder;
	if (FolderPathTxt.is_open()){
		getline(FolderPathTxt, folder);
		FolderPathTxt.close();
	}
	if (folder.empty() || !fs::exists(folder) || !fs::is_directory(folder)){
		folder= saveFolder();
	}
	return folder;
}
//FUNCTIONS END


//PLAYLIST(DOUBLY LINKED CIRCULAr LINKEDLIST): 25K-3067 Muhammad Abdul Alaam
class PNode{
	public:
		string songname;
		PNode* prev;
		PNode* next;
		PNode(){
			songname= "NULL";
			prev= NULL;
			next=NULL;	
		}
		PNode(string name){
			songname= name;
			prev=NULL;
			next=NULL;
		}
};
class Playlist{
	public:
		PNode* head;
		PNode* tail;
		int size;
		Playlist(){
			head= NULL;
			tail= NULL;
			size=0;
		}
		
		void insert(int index, string name){
			PNode* temp= new PNode(name);	
			if (head==NULL){//if nothing in playlist ignore index and create at start
				head=temp;
				tail= temp;
				head->prev= tail;
				head->next=tail;
				tail->prev= head;
				tail->next= head;
				size=1;
				return;
			}
			if (index<=0){//if use enters position 1 then for loop does not run as index=0, i<index-1=-1
				temp->next= head;
				temp->prev= tail;
				head->prev= temp;
				tail->next= temp;
				head= temp;
				size++;
				return;
			}
			PNode* curr= head;
			for (int i=0; i<index-1; i++){
			
				if (curr->next==head){//if user entered index bigger than list size just insert at end rather than throw "invalid index"
					tail->next= temp;
					temp->prev= tail;
					tail= tail->next;
					tail->next= head;
					head->prev= tail;
					size++;
					return;
				}
				
				curr=curr->next;
			}
			curr->next->prev=temp;
			temp->next= curr->next;
			temp->prev= curr;
			curr->next= temp;
			if (curr==tail) tail= temp;
			size++;
		}
		
		void remove(int index){
			if (head==NULL){
				return;
			}
			PNode* curr= head;
			for (int i=0; i<index; i++){
				if (curr->next==head){
					break;
				}
				curr= curr->next;
			}
			
			if (size==1){
				delete curr;
				head=NULL;
				tail= NULL;
				size= 0;
				return;
			}
			if (curr==head){
				head= curr->next;
				curr->prev->next= curr->next;
				curr->next->prev= curr->prev;
				curr->prev=NULL;
				curr->next=NULL;
				delete curr;
			}else if (curr==tail){
				tail= curr->prev;
				curr->prev->next= curr->next;
				curr->next->prev= curr->prev;
				curr->prev=NULL;
				curr->next=NULL;
				delete curr;
			}else{
				curr->prev->next= curr->next;
				curr->next->prev= curr->prev;
				delete curr;
			}
			size--;
		}
		
		void display(){
			clearScreen();
			PNode* curr=head;
			if (head!=NULL){
				cout<<"Current Playlist:"<<endl;
				for (int i=0; i<size; i++){
					cout<<i+1<<"-"<<curr->songname<<endl;
					curr=curr->next;
				}
			}else{
				cout<<"Playlist Empty"<<endl;
			}
		}	
		
		void play(string folder,ma_engine* engine){
			if (head==NULL){
				cout<<"Playlist Empty."<<endl;
				this_thread::sleep_for(chrono::seconds(2));
				return;
			}
			PNode* curr=head;
			char keypress='\0';
			do{
				bool auto_forward=true;	
				string filepath = folder +"/"+curr->songname; //make full path
				ma_sound sound;
			    ma_result result = ma_sound_init_from_file(engine, filepath.c_str(), 0, NULL, NULL, &sound);
			    if (result != MA_SUCCESS) {
			    	cout<<endl<<"ERROR: Song removed from folder. Please rebuild playlist."<<endl;
			    	std::this_thread::sleep_for(std::chrono::seconds(2));
			        return;
			    }
			    ma_sound_start(&sound);
			    playbackHistory.push(curr->songname);//<-----------------------------------------------------------------------STACK DATA STRUCTURE
			    bool currentlyPlaying= true;
			    clearScreen();
			    cout << "Playing '"+curr->songname+"'"<<endl;
				cout<<"Press spacebar to pause/resume"<<endl;
				cout<<"Press ESC to stop playing"<<endl;
				cout<<"Press Arrow keys: < for previous song, > for next song"<<endl;
				while(!ma_sound_at_end(&sound)){
			    	this_thread::sleep_for(chrono::milliseconds(50)); //pause processing for small breaks or cpu will be burdened
			    	if (kbhit()){
			    		keypress= _getch();
			    		if (keypress==' '){
			    			if (currentlyPlaying){
			    				ma_sound_stop(&sound);
			    				currentlyPlaying=false;
							}else{
								ma_sound_start(&sound);
								currentlyPlaying=true;
							}	
						}else if(keypress==(char)27){
							auto_forward=false;
							break;
						}else if(keypress==(char)0||keypress==(char)224){//since normal keys are between these 2 vals, must mean special key, so theres 2 bytes instead of 1
							char spkey= _getch();//read 2ns byte
							if (spkey==(char)75){//left arrow
								curr=curr->prev;
								auto_forward=false;
								break;
							}else if (spkey==(char)77){//right arrow
								curr=curr->next;
								auto_forward= false;
								break;
							}
						}
					}
					
				}
				ma_sound_uninit(&sound);
				if (auto_forward)curr=curr->next;
			}while (keypress!=(char)27);
			
		}
};

Playlist PL;//GLOBAL PLAYLIST OBJECT
void savePlaylist(){
	ofstream PlaylistTxt("Playlist.txt");
	if (PlaylistTxt.is_open()){
		if (PL.head==NULL) return;
		PNode* curr=PL.head;
		while (curr!=PL.tail){
			PlaylistTxt << curr->songname <<endl;
			curr= curr->next;
		}
		PlaylistTxt << curr->songname <<endl; //tail
	}
}
void getExistingPlaylist(){
	if (PL.head==NULL){
		ifstream PlaylistTxt("Playlist.txt");
		if (PlaylistTxt.is_open()){
			string line;
			int index=0;
			while (getline(PlaylistTxt, line)){
				PL.insert(index, line);
				index++;
			}
		}
	}
}
  

void  beginPlaylist(string folder, string FileNamesArray[], int nfiles, ma_engine* engine){
	char playlistChoice;
	do{                                                                 
		clearScreen();
		cout<<"Select playlist function:"<<endl;
		cout<<"1. Play Playlist"<<endl;
		cout<<"2. Add to playlist"<<endl;
		cout<<"3. Remove from playlist"<<endl;
		cout<<"PRESS ESC TO RETURN"<<endl;
		playlistChoice= _getch();//cin>>playlistChoice;
		//getchar();
		switch (playlistChoice){
			case '1':   
				PL.play(folder, engine); 
				break; 
			case '2':
				cout<<"All Songs:"<<endl<<endl;//list song s
				for (int i=0; i<nfiles; i++){
					cout<<i+1<<"-"<<FileNamesArray[i]<<endl;
				}
				cout<<nfiles+1<<"- <<< BACK"<<endl;
				
				int songchoice;//select song to play from lisr
				cout<<"Enter song number to add to Playlist"<<endl;
				cin>>songchoice;
				getchar();//remov \n leftover from cin
				if (songchoice<1||songchoice>nfiles){
					break;
				}
				PL.display();
				int index;
				cout<<"Enter position to insert song"<<endl;
				cin>>index;
				getchar();
				PL.insert(index-1, FileNamesArray[songchoice-1]);
				savePlaylist();
				break;
			case '3':
				PL.display();
				cout<<"Enter song number to delete"<<endl;
				cin>>index;
				getchar();
				PL.remove(index-1);
				savePlaylist();
				break;
			
			                                  
		}           
	}while(playlistChoice!=(char)27);
}
	             
//PLAYLIST STRUCTURE END

//SEARCH-AS-TYPING (TRIE): 25K-3067 Muhammad Abdul Alaam

int SATCount=1;//global var used in display function for displaying titles with title numbers
string* SATTitles= new string[0];
class SATNode{
	public:
		SATNode* next[27];
		bool titleEnd;
		string fullName;//adding after test showed full filename having dots slashes or digits cause problems we cant rebuild filename from the trie like attempted before 
		SATNode(){
			for (int i=0; i<27; i++){
				next[i]= NULL;
			}
			titleEnd= false;
		}
		SATNode(bool isEnd){
			for (int i=0; i<27; i++){
				next[i]= NULL;
			}
			titleEnd= isEnd;
		}
};

class SearchAsType{
	public:
		SATNode* root;
		string search;
		SearchAsType(){
			root=new SATNode();
			search="";
		}
		
		
		void insert(string title){
			SATNode* curr= root;
			for (int i=0; i<title.length(); i++){
				char c= title[i];
				int nextind;
				if (c==' '){
					nextind=26;
				}else if((c>='A'&&c<='Z')||(c>='a'&&c<='z')){
					nextind= (int)((c & 0b11011111)-'A');
				}else{//if anything other like . / or digit dont store
					continue;
				}
				if (curr->next[nextind]==NULL){
					curr->next[nextind]= new SATNode(false);
				}
				curr=curr->next[nextind];
			}
			curr->titleEnd=true;
			curr->fullName= title;
		}
		
		void display(SATNode* root, string searchTerm){
			if (root==NULL){
				return;
			}
			if (root->titleEnd){
				SATTitles[SATCount]=root->fullName;
				SATCount++;
				
			}
			
			for (int i=0; i<27; i++){
				if (root->next[i]!=NULL){
					display(root->next[i], searchTerm);
	
				}
			}
			
		}
		
		void searchDisplay(SATNode* root, string term){
			SATNode* curr= root;
			for (int i=0; i<term.length(); i++){
				char c= term[i];
				if (c!=' '){
					c= c & 0b11011111;
					curr= curr->next[(int)(c-'A')];
				}else{
					curr= curr->next[26];
				}
				if (curr==NULL) return;
			}
			display(curr, term);
			
		}
		
		void deleteTrieSAT(SATNode* root){
			if (root==NULL)return;
			for (int i=0; i<27; i++){
				if (root->next[i]!=NULL){
					deleteTrieSAT(root->next[i]);
				}
			}
			delete root;
		}
};

SearchAsType SAT; //global trie

string searchAsUserTypes(){//return the number user presses to select that song
	string searchTerm="";
	char key;
	do{
		clearScreen();
		cout<<"Search Term: "<<searchTerm;
		SATCount= 0;
		SAT.searchDisplay(SAT.root, searchTerm);
		cout<<endl;
		if (SATCount==0){
			cout<<endl<<"No Matching Results."<<endl;
		}
		for (int i=0; i<SATCount; i++){
			cout<<i+1<<"- "<<SATTitles[i]<<endl;	
		}
		cout<<endl<<"PRESS ESC TO RETURN"<<endl;
		key= _getch();
		if (key==(char)8 && searchTerm!=""){//8= getch() of backspace
			searchTerm.pop_back();
		}
		if (key>='A' && key <='Z' || key>='a' && key<='z'|| key==' '){
			searchTerm+=key;
		}
		
	}while (key!=(char)27 && (key<'1' || key>'9'));//27 = getch() of esc key, otherwise check if a digit was pressed
	if (key>='1' && key<='9'){
		int songchoice;
		songchoice= (int)key-'0';
		if (songchoice>0 && songchoice<=SATCount){
			return SATTitles[songchoice-1];
		}else{
			return "NULL";
		}
	}
	return "NULL";
}

void playSearched(string folder, ma_engine* engine){
	string filename= searchAsUserTypes();
	if (filename!="NULL"){
		string filepath = folder +"/"+filename; //make full path
		ma_sound sound;
	    ma_result result = ma_sound_init_from_file(engine, filepath.c_str(), 0, NULL, NULL, &sound);
	    if (result != MA_SUCCESS) {
	        return;
	    }
	    ma_sound_start(&sound);
	    playbackHistory.push(filename);//<-----------------------------------------------------------------------STACK DATA STRUCTURE
	    bool currentlyPlaying= true;
	    clearScreen();
	    cout << "Playing '"+filename+"'"<<endl;
		cout<<"Press spacebar to pause/resume"<<endl;
		cout<<"Press ESC to stop playing"<<endl;
		while(!ma_sound_at_end(&sound)){
	    	this_thread::sleep_for(chrono::milliseconds(50)); //pause processing for small breaks or cpu will be burdened
	    	if (kbhit()){
	    		char keypress= _getch();
	    		if (keypress==' '){
	    			if (currentlyPlaying){
	    				ma_sound_stop(&sound);
	    				currentlyPlaying=false;
					}else{
						ma_sound_start(&sound);
						currentlyPlaying=true;
					}	
				}else if(keypress==(char)27){
					break;
				}
			}
			
		}
		ma_sound_uninit(&sound);
	}
}


//SEARCH-AS-TYPING STRUCTURE END



//25K-3045 RAHIM NAWAB'S SECTION START

// Merge Sort

void merge(string arr[], int left, int mid, int right) {

    int n = right - left + 1;
    string* temp = new string[n];

    int i = left;
    int j = mid + 1;
    int k = 0;

    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) {
            temp[k] = arr[i];
            i++;
        }
        else {
            temp[k] = arr[j];
            j++;
        }
        k++;
    }

    while (i <= mid) {
        temp[k] = arr[i];
        i++;
        k++;
    }

    while (j <= right) {
        temp[k] = arr[j];
        j++;
        k++;
    }

    for (int x = 0; x < n; x++) {
        arr[left + x] = temp[x];
    }

    delete[] temp;
}

void mergeSort(string arr[], int left, int right) {

    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;

    mergeSort(arr, left, mid);
    mergeSort(arr, mid + 1, right);

    merge(arr, left, mid, right);
}


// Merge Sort End

// PlayBackQueue starts


#define MAX_QUEUE 100

class PlayBackQueue {
private:
    string queue[MAX_QUEUE];
    int front;
    int rear;

public:
    PlayBackQueue() {
        front = 0;
        rear = -1;
    }

    bool isEmpty() {
        return rear == -1;
    }

    bool isFull() {
        return rear == MAX_QUEUE - 1;
    }

    bool enqueue(string song) {
        if (isFull()) {
            cout << "Playback Queue is full " << endl;
            return false;
        }

        rear++;
        queue[rear] = song;

        cout << song << " added to Playback Queue" << endl;
        return true;
    }

    string peek() {
        if (isEmpty()) {
            return "";
        }

        return queue[front];
    }

    void dequeue() {
        if (isEmpty()) {
            return;
        }

        for (int i = 0; i < rear; i++) { 
            queue[i] = queue[i + 1];
        }

        rear--;

        if (rear == -1) {
            front = 0;
        }
    }

    void clear() {
        front = 0;
        rear = -1;
    }

    void display() {
        if (isEmpty()) {
            cout << "Playback Queue is empty " << endl;
            return;
        }

        cout << "Playback Queue " << endl;

        for (int i = 0; i <= rear; i++) {
            cout << i + 1 << ". " << queue[i] << endl;
        }
    }

    void playQueue(string folder, string FileNamesArray[],int nfiles, ma_engine* engine);
};

PlayBackQueue playbackQueue;


void PlayBackQueue::playQueue(string folder, string FileNamesArray[],int nfiles, ma_engine* engine) {

    bool stopQueue = false;

    while (!isEmpty()) {

        string filename = peek();
        string filepath = folder + "/" + filename;

        ma_sound sound;

        ma_result result = ma_sound_init_from_file(
            engine, filepath.c_str(), 0, NULL, NULL, &sound
        );

        if (result != MA_SUCCESS) {
            cout << "Sorry this song cannot be played " << filename << endl;
            dequeue();
            continue;
        }

        ma_sound_start(&sound);
        playbackHistory.push(filename);

        bool paused = false;
        bool skipCurrent = false;

        clearScreen();

        cout << "Now Playing " << filename << endl << endl;
        cout << "Press SPACE Key for pause/resume" << endl;
        cout << "Press E Key to add another song" << endl;
        cout << "Press N Key to skip the current song" << endl;
        cout << "Press ESC to return back to the main menu" << endl;

        while (!ma_sound_at_end(&sound) &&
               !skipCurrent && !stopQueue) {

            this_thread::sleep_for(chrono::milliseconds(50));

            if (kbhit()) {

                char keypress = _getch();

                if (keypress == ' ') {

                    paused = !paused;

                    if (paused) {
                        ma_sound_stop(&sound);
                    }
                    else {
                        ma_sound_start(&sound);
                    }
                }

                else if (keypress == 'e' || keypress == 'E') {

                    clearScreen();

                    cout << "Available Songs " << endl;

                    for (int i = 0; i < nfiles; i++) {
                        cout << i + 1 << ". "
                             << FileNamesArray[i] << endl;
                    }

                    cout << "Enter song number to be added " << endl;

                    int songchoice;
                    cin >> songchoice;

                    if (songchoice >= 1 && songchoice <= nfiles) {
                        enqueue(FileNamesArray[songchoice - 1]);
                    }
                    else {
                        cout << "Invalid song number " << endl;
                    }

                    cin.ignore(10000, '\n');

                    cout << "Currently Playing " << filename << endl;
                    cout << "Press SPACE Key for pause/resume" << endl;
                    cout << "Press E Key to add another song" << endl;
                    cout << "Press N Key to skip the current song" << endl;
                    cout << "Press ESC to return back to the main menu" << endl;
                }

                else if (keypress == 'n' || keypress == 'N') {
                    skipCurrent = true;
                }

                else if (keypress == (char)27) {
                    stopQueue = true;
                }
            }
        }

        ma_sound_uninit(&sound);

        dequeue();

        if (stopQueue) {
            clear();
            break;
        }
    }

    clearScreen();

    if (stopQueue) {
        cout << "Playback Queue has stopped " << endl;
    }
    else {
        cout << "Playback Queue is finished " << endl;
    }
}



void beginPlaybackQueue(string folder, string FileNamesArray[],int nfiles, ma_engine* engine) {

    if (nfiles == 0) {
        cout << "No songs available " << endl;
        return;
    }

    clearScreen();

    cout << "Available Songs " << endl << endl;

    for (int i = 0; i < nfiles; i++) {
        cout << i + 1 << ". " << FileNamesArray[i] << endl;
    }

    cout << "\n0. Return to Main Menu" << endl;
    cout << "Select the first song to start Playback Queue: " << endl;

    int songchoice;
    cin >> songchoice;

    if (songchoice == 0) {
        return;
    }

    if (songchoice < 1 || songchoice > nfiles) {
        cout << "Invalid song number " << endl;
        return;
    }

    playbackQueue.enqueue(FileNamesArray[songchoice - 1]);

    cin.ignore(10000, '\n');

    playbackQueue.playQueue(folder, FileNamesArray, nfiles, engine);
}




//RAHIM's SECTION END





int main() {
	ma_engine engine;
    if (ma_engine_init(NULL, &engine) != MA_SUCCESS) {
        exit(1);
	}
	                                                     
folder_initialization://label so if user changes music folder program can jump back here and reinitialise
	string folder= checkFolderSaved();
	vector<string> mp3files;
	for (auto& file : fs::directory_iterator(folder)){//for each loop going over each file in folder
		if (file.is_regular_file()){
			string ext = file.path().extension().string();
			if (ext==".mp3"){
				mp3files.push_back(file.path().filename().string());//add filename to array
			}
		}
	}
	string FileNamesArray[mp3files.size()]; //<----------STRING ARR FOR DATA STRUCTURESS
	int nfiles= mp3files.size();
	for (int i=0; i<nfiles; i++){
		FileNamesArray[i]= mp3files[i];
	}
	//FOLDER INITIALIZING END (filenames extracted into array now we only use that
	//SORT FILENAMES
	mergeSort(FileNamesArray, 0, nfiles - 1); // Merge sort will sort via filename
	//INITIALIZE TRIE
	SAT.deleteTrieSAT(SAT.root); 
	SAT.root=new SATNode();
	for (int i=0; i<nfiles; i++){
		SAT.insert(FileNamesArray[i]);
	}
	delete[] SATTitles;
	SATTitles= new string[nfiles];
	SATCount= 0;
	//TRIE INITIALIZATION END
	
	getExistingPlaylist();
	char choice;
	cout<<"Welcome to Structured Sound!"<<endl<<endl;
	
	do {
		clearScreen();
		cout<<"1. Play a song directly"<<endl;
		cout<<"2. Playlist"<<endl;
		cout<<"3. Change Music Folder"<<endl;
		cout<<"4. Search and Play"<<endl;
		cout<<"5. Playback History"<<endl;
		cout<<"6. PlayBack Queue"<<endl;
		cout<<"PRESS ESC TO EXIT"<<endl;
		cout<<endl<<"Press the number key of your choice"<<endl;
		choice= _getch();
		cout<<endl;
		
		switch (choice){
			case '1':
				directPlay(folder, FileNamesArray, nfiles, &engine);
				break;
			case '2':
				beginPlaylist(folder,FileNamesArray, nfiles, &engine);
				break;
			case '3':
				saveFolder();
				goto folder_initialization;
				break;
			case '4':
				playSearched(folder, &engine);
				break;
			case '5':
				int historyChoice;
				do {
					clearScreen();
					
					cout << "PlayBack History " << endl;
					cout << "1. Display History" << endl;
                    cout << "2. View Most Recently Played Song" << endl;
                    cout << "3. Remove Most Recent Song" << endl;
                    cout << "4. Return to Main Menu" << endl;
                    
                    cout << "Enter choice: ";
                    cin >> historyChoice;
                    
                    switch(historyChoice) {
                    	case 1:
                    		playbackHistory.display();
                    		break;
                    	case 2:
                    		 playbackHistory.peek();
                    		 break;
                        case 3:
                        	playbackHistory.pop();
                        	break;
                        case 4:
                        	break;
                        default:
                        	cout << "The number you wrote is invalid " << endl;
					}
					if (historyChoice != 4) {
						cout << "\nPress Enter to continue ";
                        cin.ignore();
                        cin.get();
					}

				} while (historyChoice != 4);
				break;
			case '6':
				beginPlaybackQueue(folder, FileNamesArray, nfiles, &engine);
				break;	
		}
	}while (choice!=(char)27);
	
	
	ma_engine_uninit(&engine);
}

                           