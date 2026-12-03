#include <windows.h>   // nodrošina spēles logu, pogu un citu elementu darbību.
#include <string>      // ļauj saglabāt un apstrādāt tekstu.
#include <fstream>     // nodrošina datu lasīšanu un saglabāšanu failos.
#include <cstdio>      // ļauj formatēt tekstu un datumu.
#include <cstdlib>     // nodrošina nejaušo skaitļu ģenerēšanu.
#include <ctime>       // nodrošina pašreizējā laika iegūšanu.

// audio bibliotēka
#define MINIAUDIO_IMPLEMENTATION // ieslēdz miniaudio bibliotēkas darbību šajā failā.
#include "miniaudio.h"            // nodrošina skaņu atskaņošanu spēlē.
using namespace std; // ļauj rakstīt string, nevis std::string.

// pogu numuri
#define BTN_PLAY 1          // play pogas numurs.
#define BTN_EXIT 2          // exit pogas numurs.
#define BTN_CONTINUE 3      // continue pogas numurs.
#define BTN_BACK 4          // back pogas numurs.
#define BTN_SUBMIT 5        // submit answer pogas numurs.
#define BTN_NEXT 6          // next question pogas numurs.
#define BTN_RESTART 7       // play again pogas numurs.
#define BTN_HOME 8          // main menu pogas numurs.
#define BTN_SCORES 9        // my scores pogas numurs.
#define BTN_SCORES_BACK 10  // atgriešanās pogas numurs.

// vienas grāmatas struktūra
struct Book {             // saglabā vienas grāmatas informāciju.
    string title;         // grāmatas nosaukums.
    string description;   // grāmatas apraksts, pēc kura jāuzmin nosaukums.
};

// konstantes

const int BOOK_COUNT = 20;                  // kopējais grāmatu skaits spēlē.
const int QUESTIONS_PER_GAME = 5;           // jautājumu skaits vienā spēlē.
const char* SCORE_FILE = "scores.txt";      // faila nosaukums, kurā saglabājas rezultāti.

const COLORREF PINK_BG = RGB(255, 239, 247); // spēles gaiši rozā fona krāsa.
const COLORREF TEXT_COLOR = RGB(115, 70, 100); // spēles teksta tumši rozā krāsa.

// grāmatu masīvs

Book books[BOOK_COUNT] = { // saglabā visas 20 spēlē izmantotās grāmatas.
    {"Harry Potter", "A young wizard discovers his magical powers and attends Hogwarts school."},
    {"The Hobbit", "A small hobbit goes on an unexpected adventure with dwarves and a wizard."},
    {"The Hunger Games", "A girl volunteers to participate in a dangerous televised competition."},
    {"Alice in Wonderland", "A young girl follows a white rabbit into a strange fantasy world."},
    {"The Little Prince", "A pilot meets a mysterious little boy from another planet."},
    {"Twilight", "A teenage girl falls in love with a mysterious vampire."},
    {"The Lord of the Rings", "A hobbit must destroy a powerful ring to save Middle-earth."},
    {"The Great Gatsby", "A mysterious millionaire throws extravagant parties while chasing his past love."},
    {"Pride and Prejudice", "Elizabeth Bennet meets the wealthy and seemingly arrogant Mr. Darcy."},
    {"The Fault in Our Stars", "Two teenagers meet at a support group and fall in love."},
    {"The Chronicles of Narnia", "Four children discover a magical world inside an old wardrobe."},
    {"The Maze Runner", "A boy wakes up in a mysterious place surrounded by enormous walls."},
    {"Divergent", "A girl lives in a society where people are divided into different groups."},
    {"Dracula", "A mysterious vampire from Transylvania travels to England."},
    {"Frankenstein", "A scientist creates a living creature using body parts."},
    {"The Secret Garden", "A young girl discovers a hidden garden at her uncle's home."},
    {"Sherlock Holmes", "A brilliant detective solves mysterious crimes with his friend Watson."},
    {"The Jungle Book", "A boy raised by wolves grows up in the Indian jungle."},
    {"Matilda", "A clever young girl discovers she has extraordinary powers."},
    {"Peter Pan", "A boy who never grows up takes children to a magical island."}
};

// citi svarīgie mainīgie

// loga elementi
HWND titleText, subtitleText;       // galvenā virsraksta un apakšvirsraksta elementi.
HWND playButton, exitButton, scoresButton; // galvenās izvēlnes pogas.
HWND nameLabel, nameInput;          // spēlētāja vārda uzraksts un ievades lauks.
HWND continueButton, backButton;     // continue un back pogas.
HWND questionText, descriptionText; // jautājuma numurs un grāmatas apraksts.
HWND answerInput, submitButton;     // atbildes ievades lauks un pārbaudes poga.
HWND feedbackText, nextButton;       // atbildes paziņojums un nākamā jautājuma poga.
HWND restartButton, homeButton;      // spēles atkārtošanas un sākuma izvēlnes pogas.
HWND scoresText, scoresBackButton;   // iepriekšējo rezultātu saraksts un atgriešanās poga.

HFONT titleFont, normalFont, smallFont; // spēlē izmantotie dažāda izmēra fonti.
HBRUSH backgroundBrush;                // spēles loga fona krāsas iestatījums.

string playerName;       // spēlētāja ievadītais vārds.
int questionNumber = 0;  // pašreizējā jautājuma numurs.
int correctAnswers = 0;  // spēlētāja pareizo atbilžu skaits.
bool resultSaved = false; // norāda, vai spēles rezultāts jau saglabāts.

int selectedBooks[QUESTIONS_PER_GAME]; // saglabā piecu spēlei izvēlēto grāmatu numurus.

// mainīgie audio darbībai
ma_engine audioEngine;    // pārvalda visu spēles skaņu atskaņošanu.
bool audioReady = false;  // norāda, vai skaņu atskaņošana darbojas.

// funkcija skaņas atskaņošanai
void PlaySoundFile(const char* fileName) { // atskaņo norādīto skaņu, ja audio sistēma darbojas.
    if (audioReady) {                       // pārbauda, vai skaņu atskaņošana ir pieejama.
        ma_engine_play_sound(&audioEngine, fileName, NULL); // atskaņo norādīto skaņas failu.
    }
}

// ai palīdzība: izmantoju miniaudio bibliotēkas funkcijas, jo skaņu atskaņošana nav parasta c++ teksta darbība.
// ma_engine_play_sound atskaņo izvēlēto skaņu spēles laikā.

// izmantotās funkcijas

void ShowMainMenu();       // parāda galveno izvēlni.
void ShowNameScreen();     // parāda spēlētāja vārda ievadīšanas ekrānu.
void StartGame();          // sāk jaunu spēli.
void ShowQuestion();       // parāda nākamo jautājumu.
void CheckAnswer(HWND window); // pārbauda spēlētāja atbildi.
void NextQuestion();       // pāriet uz nākamo jautājumu.
void ShowResult();         // parāda spēles rezultātu.
void ShowScores();         // parāda iepriekšējo spēļu rezultātus.


// palīgfunkcijas tekstu apstrādei

// pārveido tekstu uz mazajiem burtiem un noņem atstarpes
string Normalize(string text) { // sagatavo tekstu, lai to varētu vieglāk salīdzināt.
    string result = "";          // saglabā pārveidoto tekstu.

    for (int i = 0; i < (int)text.length(); i++) { // pārbauda katru teksta simbolu.
        char c = text[i];                           // iegūst pašreizējo simbolu.

        if (c >= 'A' && c <= 'Z') // pārbauda, vai burts ir lielais angļu burts.
            c = (char)(c + 32);    // pārvērš lielo burtu par mazo.

        result = result + c;       // pievieno simbolu pārveidotajam tekstam.
    }

    while (result.length() > 0 && result[0] == ' ') // pārbauda, vai teksta sākumā ir liekas atstarpes.
        result.erase(0, 1);                         // noņem atstarpi no teksta sākuma.

    while (result.length() > 0 && result.back() == ' ') // pārbauda, vai teksta beigās ir liekas atstarpes.
        result.pop_back();                              // noņem atstarpi no teksta beigām.

    return result; // atgriež pārveidoto tekstu.
}

// ai palīdzība: izmantoju šo teksta apstrādes risinājumu, lai spēle atpazītu vienādas atbildes arī tad, ja izmantoti lielie burti vai liekas atstarpes.

// no rindas paņem vajadzīgo daļu
string GetPart(string line, int partNumber) { // atrod un atgriež konkrētu daļu no teksta rindas.
    int current = 0;                           // seko līdzi pašreizējās daļas numuram.
    string part = "";                          // saglabā atrasto teksta daļu.

    for (int i = 0; i < (int)line.length(); i++) { // pārbauda katru rindas simbolu.
        if (line[i] == '|')                       // pārbauda, vai atrasts daļu atdalītājs.
            current++;                             // pāriet pie nākamās teksta daļas.
        else if (current == partNumber)            // pārbauda, vai atrodas vajadzīgajā daļā.
            part = part + line[i];                 // pievieno simbolu atrastajai daļai.
    }

    return part; // atgriež vajadzīgo teksta daļu.
}


// loga elementu izveides funkcijas

// izveido burtu veidu
HFONT MakeFont(int size, int weight, const char* name) { // izveido fontu ar norādīto izmēru, biezumu un nosaukumu.
    return CreateFontA( // izveido jaunu fontu.
        size,           // nosaka fonta izmēru.
        0, 0, 0,         // izmanto noklusējuma iestatījumus.
        weight,          // nosaka burtu biezumu.
        FALSE, FALSE, FALSE, // neizmanto slīprakstu, pasvītrojumu vai pārsvītrojumu.
        DEFAULT_CHARSET, // izmanto noklusējuma rakstzīmju kopu.
        OUT_DEFAULT_PRECIS, // izmanto noklusējuma fonta precizitāti.
        CLIP_DEFAULT_PRECIS, // izmanto noklusējuma teksta apgriešanas iestatījumus.
        CLEARTYPE_QUALITY, // uzlabo burtu skaidrību ekrānā.
        DEFAULT_PITCH,    // izmanto noklusējuma burtu atstarpes iestatījumu.
        name              // nosaka fonta nosaukumu.
    );
}

// izveido uzrakstu
HWND CreateText(HWND window, const char* text, int x, int y, int width, int height, HFONT font) { // izveido teksta elementu ar norādītajiem iestatījumiem.
    HWND control = CreateWindowA( // izveido jaunu teksta elementu.
        "STATIC", text,            // nosaka teksta elementa veidu un tā saturu.
        WS_CHILD | WS_VISIBLE | SS_CENTER, // parāda tekstu logā un novieto to centrā.
        x, y, width, height,       // nosaka elementa atrašanās vietu un izmēru.
        window, NULL, NULL, NULL   // piesaista elementu spēles logam.
    );

    SendMessageA(control, WM_SETFONT, (WPARAM)font, TRUE); // piešķir tekstam izvēlēto fontu.
    return control; // atgriež izveidoto teksta elementu.
}

// izveido pogu
HWND CreateButton(HWND window, const char* text, int id, int x, int y, int width, int height) { // izveido pogu ar norādīto tekstu un izmēru.
    HWND button = CreateWindowA( // izveido jaunu pogu.
        "BUTTON", text,          // nosaka pogas veidu un uzrakstu.
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, // iestata pogu kā redzamu un nospiežamu.
        x, y, width, height,     // nosaka pogas atrašanās vietu un izmēru.
        window,                  // piesaista pogu spēles logam.
        (HMENU)(INT_PTR)id,      // piešķir pogai numuru, pēc kura var noteikt nospiesto pogu.
        NULL, NULL               // izmanto pārējos noklusējuma iestatījumus.
    );

    SendMessageA(button, WM_SETFONT, (WPARAM)normalFont, TRUE); // piešķir pogai parasto fontu.
    return button; // atgriež izveidoto pogu.
}

// izveido teksta ievades lauku
HWND CreateEdit(HWND window, int x, int y, int width, int height) { // izveido teksta ievades lauku ar norādīto izmēru.
    HWND edit = CreateWindowA( // izveido jaunu teksta ievades lauku.
        "EDIT", "",              // nosaka ievades lauka veidu un sākotnēji tukšu saturu.
        WS_CHILD | WS_BORDER | ES_CENTER, // pievieno lauka apmali un novieto tekstu centrā.
        x, y, width, height,     // nosaka lauka atrašanās vietu un izmēru.
        window, NULL, NULL, NULL // piesaista ievades lauku spēles logam.
    );

    SendMessageA(edit, WM_SETFONT, (WPARAM)normalFont, TRUE); // piešķir ievades laukam parasto fontu.
    return edit; // atgriež izveidoto ievades lauku.
}

// paslēpj visus loga elementus
void HideAllControls() { // paslēpj visus pašlaik izveidotos ekrāna elementus.
    HWND controls[] = { // apkopo visus spēles loga elementus vienā sarakstā.
        titleText, subtitleText, // virsraksts un apakšvirsraksts.
        playButton, exitButton, scoresButton, // galvenās izvēlnes pogas.
        nameLabel, nameInput, continueButton, backButton, // vārda ievadīšanas elementi.
        questionText, descriptionText, answerInput, // jautājuma elementi.
        submitButton, feedbackText, nextButton, // atbildes un nākamā jautājuma elementi.
        restartButton, homeButton, // rezultāta ekrāna pogas.
        scoresText, scoresBackButton // rezultātu ekrāna elementi.
    };

    for (HWND control : controls) { // pārbauda katru elementu sarakstā.
        if (control) // pārliecinās, ka elements eksistē.
            ShowWindow(control, SW_HIDE); // paslēpj attiecīgo elementu.
    }
}


// darbs ar failu, kurā saglabājas iepriekšējo spēļu rezultāti

// saskaita, cik reižu spēlētājs jau ir spēlējis
int CountPlayerAttempts(const string& name) { // nosaka, cik spēļu rezultātu jau ir saglabāts konkrētajam spēlētājam.
    ifstream file(SCORE_FILE); // nolasa iepriekš saglabātos rezultātus.

    string line; // saglabā pašreizējo nolasīto rindu.
    int attempts = 0; // sākotnējais spēļu skaits ir nulle.

    while (getline(file, line)) { // apstrādā katru rezultātu faila rindu.
        string savedName = GetPart(line, 0); // iegūst konkrētā rezultāta spēlētāja vārdu.

        if (Normalize(savedName) == Normalize(name)) // pārbauda, vai atrastais vārds sakrīt ar ievadīto.
            attempts++; // palielina spēlētāja spēļu skaitu par vienu.
    }
    file.close(); // pabeidz darbu ar rezultātu failu.

    return attempts; // atgriež kopējo atrasto spēļu skaitu.
}

// saglabā spēles rezultātu failā
void SaveResult() { // saglabā pašreizējās spēles rezultātu.
    if (resultSaved) // pārbauda, vai rezultāts jau ir saglabāts.
        return; // neļauj vienu rezultātu saglabāt atkārtoti.

    string safeName = playerName; // izveido spēlētāja vārda kopiju.

    for (char& c : safeName) { // pārbauda katru simbolu spēlētāja vārdā.
        if (c == '|') // pārbauda, vai vārdā ir datu atdalītājs.
            c = '/'; // aizvieto atdalītāju ar slīpsvītru.
    }

    int attemptNumber = CountPlayerAttempts(safeName) + 1; // nosaka spēles kārtas numuru.

    SYSTEMTIME now; // saglabā pašreizējā datuma un laika informāciju.
    GetLocalTime(&now); // iegūst pašreizējo datumu un laiku.

    char date[30]; // saglabā datumam un laikam paredzēto tekstu.

    sprintf_s(date, "%02d.%02d.%04d %02d:%02d", // izveido datumu un laiku vajadzīgajā formātā.
        now.wDay, now.wMonth, now.wYear, // pievieno dienu, mēnesi un gadu.
        now.wHour, now.wMinute); // pievieno stundas un minūtes.

    ofstream file(SCORE_FILE, ios::app); // pievieno jauno rezultātu faila beigās.

    if (!file.is_open()) { // pārbauda, vai rezultātu saglabāšana ir iespējama.
        MessageBoxA(NULL, "Could not save the result!", "BookWorm", MB_OK | MB_ICONERROR); // parāda kļūdas paziņojumu.
        return; // pārtrauc rezultāta saglabāšanu.
    }

    file << safeName << "|" // saglabā spēlētāja vārdu.
         << attemptNumber << "|" // saglabā spēles kārtas numuru.
         << correctAnswers << "/" << QUESTIONS_PER_GAME << "|" // saglabā pareizo atbilžu skaitu.
         << date << "\n"; // saglabā spēles datumu un sāk jaunu rindu.

    file.close(); // pabeidz rezultāta ierakstīšanu.

    resultSaved = true; // atzīmē, ka rezultāts ir saglabāts.
}

// ai palīdzība: izmantoju faila pierakstīšanas risinājumu, lai spēles rezultāti nepazustu pēc programmas aizvēršanas. katrs rezultāts tiek saglabāts atsevišķā rindā.


// GALVENIE SPELES EKRANI

// galvenā izvēlne
void ShowMainMenu() { // parāda spēles sākuma izvēlni.
    HideAllControls(); // paslēpj iepriekšējā ekrāna elementus.

    SetWindowTextA(titleText, "BookWorm"); // maina galveno virsrakstu.
    SetWindowTextA(subtitleText, "A little adventure between the pages"); // maina apakšvirsrakstu.

    ShowWindow(titleText, SW_SHOW); // parāda galveno virsrakstu.
    ShowWindow(subtitleText, SW_SHOW); // parāda apakšvirsrakstu.
    ShowWindow(playButton, SW_SHOW); // parāda play pogu.
    ShowWindow(scoresButton, SW_SHOW); // parāda my scores pogu.
    ShowWindow(exitButton, SW_SHOW); // parāda exit pogu.
}

// vārda ievades ekrāns
void ShowNameScreen() { // parāda ekrānu spēlētāja vārda ievadīšanai.
    HideAllControls(); // paslēpj iepriekšējā ekrāna elementus.

    SetWindowTextA(titleText, "Welcome, Book Lover!"); // maina ekrāna virsrakstu.
    SetWindowTextA(subtitleText, "Your little reading adventure starts here"); // maina apakšvirsrakstu.

    ShowWindow(titleText, SW_SHOW); // parāda virsrakstu.
    ShowWindow(subtitleText, SW_SHOW); // parāda apakšvirsrakstu.
    ShowWindow(nameLabel, SW_SHOW); // parāda jautājumu par spēlētāja vārdu.
    ShowWindow(nameInput, SW_SHOW); // parāda vārda ievades lauku.
    ShowWindow(continueButton, SW_SHOW); // parāda continue pogu.
    ShowWindow(backButton, SW_SHOW); // parāda back pogu.
    SetFocus(nameInput); // ļauj uzreiz rakstīt vārda ievades laukā.
}

// rezultātu saraksta ekrāns
void ShowScores() { // parāda visus iepriekš saglabātos spēles rezultātus.
    HideAllControls(); // paslēpj iepriekšējā ekrāna elementus.

    SetWindowTextA(titleText, "My Scores"); // maina rezultātu ekrāna virsrakstu.
    SetWindowTextA(subtitleText, "A collection of your reading adventures"); // maina apakšvirsrakstu.

    ifstream file(SCORE_FILE); // iegūst iepriekš saglabātos spēļu rezultātus.

    string line; // saglabā pašreizējo nolasīto rindu.
    string output = ""; // veido tekstu, kuru parādīs rezultātu ekrānā.

    while (getline(file, line)) { // apstrādā katru saglabāto rezultātu.
        output += "  PLAYER: " + GetPart(line, 0) + "\r\n"; // pievieno spēlētāja vārdu.
        output += "      Attempt: " + GetPart(line, 1) + "\r\n"; // pievieno spēles kārtas numuru.
        output += "      Result: " + GetPart(line, 2) + "\r\n"; // pievieno pareizo atbilžu skaitu.
        output += "      Date: " + GetPart(line, 3) + "\r\n"; // pievieno spēles datumu.
        output += "  ----------------------------------------\r\n\r\n"; // atdala vienu rezultātu no nākamā.
    }

    file.close(); // pabeidz iepriekšējo rezultātu nolasīšanu.

    if (output == "") { // pārbauda, vai ir saglabāti kādi spēles rezultāti.
        output = "No game results yet!\r\n\r\n"; // parāda paziņojumu, ja rezultātu vēl nav.
        output += "Complete your first game to see your results here."; // paskaidro, kā parādīties pirmajam rezultātam.
    }

    SetWindowTextA(scoresText, output.c_str()); // parāda visus sagatavotos rezultātus ekrānā.

    ShowWindow(titleText, SW_SHOW); // parāda virsrakstu.
    ShowWindow(subtitleText, SW_SHOW); // parāda apakšvirsrakstu.
    ShowWindow(scoresText, SW_SHOW); // parāda rezultātu sarakstu.
    ShowWindow(scoresBackButton, SW_SHOW); // parāda atgriešanās pogu.
}

// jautājuma ekrāns
void ShowQuestion() { // parāda pašreizējo jautājumu un grāmatas aprakstu.
    HideAllControls(); // paslēpj iepriekšējā ekrāna elementus.

    SetWindowTextA(titleText, "Guess the Book!"); // maina jautājuma ekrāna virsrakstu.

    string welcome = "Good luck, " + playerName + "!"; // izveido sveicienu ar spēlētāja vārdu.
    SetWindowTextA(subtitleText, welcome.c_str()); // parāda sveicienu ekrānā.

    string question = "Question " + to_string(questionNumber + 1) // izveido pašreizējā jautājuma numuru.
        + " of " + to_string(QUESTIONS_PER_GAME); // pievieno kopējo jautājumu skaitu.

    SetWindowTextA(questionText, question.c_str()); // parāda jautājuma numuru.

    int index = selectedBooks[questionNumber]; // iegūst pašreizējās grāmatas numuru.

    SetWindowTextA(descriptionText, books[index].description.c_str()); // parāda izvēlētās grāmatas aprakstu.

    SetWindowTextA(answerInput, ""); // nodzēš iepriekš ievadīto atbildi.
    SetWindowTextA(feedbackText, ""); // nodzēš iepriekšējo paziņojumu.

    ShowWindow(titleText, SW_SHOW); // parāda virsrakstu.
    ShowWindow(subtitleText, SW_SHOW); // parāda sveicienu.
    ShowWindow(questionText, SW_SHOW); // parāda jautājuma numuru.
    ShowWindow(descriptionText, SW_SHOW); // parāda grāmatas aprakstu.
    ShowWindow(answerInput, SW_SHOW); // parāda atbildes ievades lauku.
    ShowWindow(submitButton, SW_SHOW); // parāda atbildes pārbaudes pogu.

    SetFocus(answerInput); // ļauj uzreiz rakstīt atbildes laukā.
}

// rezultāta ekrāns
void ShowResult() { // parāda spēles beigu rezultātu.
    HideAllControls(); // paslēpj iepriekšējā ekrāna elementus.

    SaveResult(); // saglabā pabeigtās spēles rezultātu.

    // spēles beigu skaņa
    PlaySoundFile("win.wav"); // atskaņo skaņu pēc spēles pabeigšanas.

    SetWindowTextA(titleText, "You Did It!"); // maina beigu ekrāna virsrakstu.

    string message = "Well done, " + playerName + "!"; // izveido apsveikumu ar spēlētāja vārdu.
    SetWindowTextA(subtitleText, message.c_str()); // parāda apsveikumu ekrānā.

    string result = "You got " + to_string(correctAnswers) // pievieno spēlētāja pareizo atbilžu skaitu.
        + " out of " + to_string(QUESTIONS_PER_GAME) + " correct!"; // pievieno kopējo jautājumu skaitu.

    SetWindowTextA(feedbackText, result.c_str()); // parāda gala rezultātu.

    ShowWindow(titleText, SW_SHOW); // parāda virsrakstu.
    ShowWindow(subtitleText, SW_SHOW); // parāda apsveikumu.
    ShowWindow(feedbackText, SW_SHOW); // parāda gala rezultātu.
    ShowWindow(restartButton, SW_SHOW); // parāda play again pogu.
    ShowWindow(homeButton, SW_SHOW); // parāda main menu pogu.
}

// PATI SPELES LOĢIKA

// sāk jaunu spēli un izvēlas 5 dažādas grāmatas
void StartGame() { // sāk jaunu spēli un sagatavo jautājumus.
    questionNumber = 0; // sāk jautājumu skaitīšanu no pirmā jautājuma.
    correctAnswers = 0; // atiestata pareizo atbilžu skaitu.
    resultSaved = false; // ļauj saglabāt jaunās spēles rezultātu.

    int count = 0; // skaita, cik grāmatas jau ir izvēlētas.

    while (count < QUESTIONS_PER_GAME) { // turpina izvēlēties grāmatas, līdz ir piecas.
        int number = rand() % BOOK_COUNT; // izvēlas nejaušu grāmatu no visa saraksta.

        bool alreadyUsed = false; // sākumā pieņem, ka grāmata vēl nav izvēlēta.

        for (int i = 0; i < count; i++) { // pārbauda visas iepriekš izvēlētās grāmatas.
            if (selectedBooks[i] == number) // pārbauda, vai grāmata jau ir izvēlēta.
                alreadyUsed = true; // atzīmē, ka šī grāmata jau ir izmantota.
        }

        if (alreadyUsed == false) { // pārbauda, vai grāmata nav izvēlēta iepriekš.
            selectedBooks[count] = number; // saglabā izvēlētās grāmatas numuru.
            count++; // palielina izvēlēto grāmatu skaitu.
        }
    }

    ShowQuestion(); // sāk spēli ar pirmo jautājumu.
}

// ai palīdzība: izmantoju nejaušu grāmatu izvēli un atkārtojumu pārbaudi, lai katrā spēlē būtu piecas dažādas grāmatas.

// pārbauda spēlētāja atbildi
void CheckAnswer(HWND window) { // pārbauda, vai spēlētāja ievadītais grāmatas nosaukums ir pareizs.
    char answer[200]; // saglabā spēlētāja ievadīto atbildi.

    GetWindowTextA(answerInput, answer, 200); // iegūst tekstu no atbildes lauka.

    string playerAnswer = Normalize(answer); // sagatavo atbildi salīdzināšanai.

    if (playerAnswer == "") { // pārbauda, vai atbilde nav tukša.
        MessageBoxA(window, "Please enter your answer!", "BookWorm", MB_OK | MB_ICONWARNING); // parāda brīdinājumu par tukšu atbildi.
        return; // pārtrauc pārbaudi, jo atbilde nav ievadīta.
    }

    int index = selectedBooks[questionNumber]; // nosaka, kura grāmata jāuzmin šajā jautājumā.

    if (playerAnswer == Normalize(books[index].title)) { // salīdzina ievadīto atbildi ar pareizo grāmatas nosaukumu.
        SetWindowTextA(feedbackText, "Correct! You are amazing!"); // parāda paziņojumu par pareizu atbildi.

        correctAnswers++; // palielina pareizo atbilžu skaitu par vienu.

        // pareizās atbildes skaņa
        PlaySoundFile("correct.wav"); // atskaņo pareizās atbildes skaņu.
    }
    else { // izpilda šo daļu, ja atbilde ir nepareiza.
        string message = "Not quite! The answer was: " + books[index].title; // izveido paziņojumu ar pareizo grāmatas nosaukumu.

        SetWindowTextA(feedbackText, message.c_str()); // parāda pareizo atbildi ekrānā.

        // nepareizās atbildes skaņa
        PlaySoundFile("wrong.wav"); // atskaņo nepareizās atbildes skaņu.
    }

    ShowWindow(feedbackText, SW_SHOW); // parāda paziņojumu par atbildi.
    ShowWindow(answerInput, SW_HIDE); // paslēpj atbildes ievades lauku.
    ShowWindow(submitButton, SW_HIDE); // paslēpj atbildes pārbaudes pogu.

    if (questionNumber == QUESTIONS_PER_GAME - 1) // pārbauda, vai ir atbildēts uz pēdējo jautājumu.
        SetWindowTextA(nextButton, "Finish Game"); // maina pogas tekstu uz spēles pabeigšanu.
    else // ja vēl ir palikuši jautājumi.
        SetWindowTextA(nextButton, "Next Question"); // iestata pogas tekstu nākamajam jautājumam.

    ShowWindow(nextButton, SW_SHOW); // parāda pogu, lai turpinātu spēli.
}

// pāriet uz nākamo jautājumu vai beidz spēli
void NextQuestion() { // pārslēdz spēli uz nākamo jautājumu vai rezultātu ekrānu.
    questionNumber++; // palielina jautājuma numuru par vienu.

    if (questionNumber < QUESTIONS_PER_GAME) // pārbauda, vai vēl ir neatbildēti jautājumi.
        ShowQuestion(); // parāda nākamo jautājumu.
    else // ja visi jautājumi ir pabeigti.
        ShowResult(); // parāda spēles gala rezultātu.
}

// pārbauda spēlētāja vārdu
void CheckName(HWND window) { // pārbauda, vai spēlētājs ir ievadījis savu vārdu.
    char name[100]; // saglabā ievadīto vārdu.

    GetWindowTextA(nameInput, name, 100); // iegūst vārdu no ievades lauka.

    playerName = name; // saglabā vārdu mainīgajā playerName.

    if (Normalize(playerName) == "") { // pārbauda, vai vārda lauks nav atstāts tukšs.
        MessageBoxA(window, "Please enter your name first!", "BookWorm", MB_OK | MB_ICONWARNING); // parāda brīdinājumu par neievadītu vārdu.
    }
    else { // ja spēlētāja vārds ir ievadīts.
        StartGame(); // sāk jaunu spēli.
    }
}

// LOGU APSTRADE KAD KAUTKAM JANOTIEK

LRESULT CALLBACK WindowProcedure(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) { // nosaka, kā programma reaģē uz dažādiem loga notikumiem.
    switch (message) { // pārbauda, kāds notikums ir noticis.

    case WM_CREATE: // izpilda šo daļu, kad tiek izveidots spēles logs.
        titleFont = MakeFont(42, FW_BOLD, "Georgia"); // izveido lielu un treknu virsraksta fontu.
        normalFont = MakeFont(20, FW_NORMAL, "Segoe UI"); // izveido parasto teksta fontu.
        smallFont = MakeFont(17, FW_NORMAL, "Segoe UI"); // izveido mazāku teksta fontu.

        // galvenā izvēlne
        titleText = CreateText(hwnd, "BookWorm", 100, 45, 600, 65, titleFont); // izveido spēles galveno virsrakstu.
        subtitleText = CreateText(hwnd, "A little adventure between the pages", 100, 115, 600, 35, normalFont); // izveido apakšvirsrakstu.

        playButton = CreateButton(hwnd, "Play", BTN_PLAY, 250, 210, 300, 50); // izveido spēles sākšanas pogu.
        scoresButton = CreateButton(hwnd, "My Scores", BTN_SCORES, 250, 280, 300, 50); // izveido iepriekšējo rezultātu pogu.
        exitButton = CreateButton(hwnd, "Exit", BTN_EXIT, 250, 350, 300, 50); // izveido spēles aizvēršanas pogu.

        // vārda ievades ekrāns
        nameLabel = CreateText(hwnd, "What should we call you?", 200, 200, 400, 40, normalFont); // izveido jautājumu par spēlētāja vārdu.
        nameInput = CreateEdit(hwnd, 250, 250, 300, 40); // izveido vietu spēlētāja vārda ievadīšanai.

        continueButton = CreateButton(hwnd, "Continue", BTN_CONTINUE, 250, 320, 300, 50); // izveido turpināšanas pogu.
        backButton = CreateButton(hwnd, "Back", BTN_BACK, 250, 390, 300, 50); // izveido atgriešanās pogu.

        // jautājumu ekrāns
        questionText = CreateText(hwnd, "Question 1 of 5", 150, 165, 500, 40, normalFont); // izveido vietu jautājuma numuram.
        descriptionText = CreateText(hwnd, "", 120, 225, 560, 85, normalFont); // izveido vietu grāmatas aprakstam.

        answerInput = CreateEdit(hwnd, 250, 330, 300, 40); // izveido vietu spēlētāja atbildei.
        submitButton = CreateButton(hwnd, "Submit Answer", BTN_SUBMIT, 250, 395, 300, 50); // izveido atbildes iesniegšanas pogu.

        feedbackText = CreateText(hwnd, "", 100, 450, 600, 40, normalFont); // izveido vietu paziņojumam par atbildi.
        nextButton = CreateButton(hwnd, "Next Question", BTN_NEXT, 250, 395, 300, 50); // izveido nākamā jautājuma pogu.

        // rezultāta ekrāns
        restartButton = CreateButton(hwnd, "Play Again", BTN_RESTART, 250, 310, 300, 50); // izveido spēles atkārtošanas pogu.
        homeButton = CreateButton(hwnd, "Main Menu", BTN_HOME, 250, 380, 300, 50); // izveido atgriešanās pogu uz galveno izvēlni.

        // rezultātu saraksta ekrāns
        scoresText = CreateWindowA( // izveido vietu iepriekšējo rezultātu parādīšanai.
            "EDIT", "", // nosaka rezultātu teksta lauka veidu un sākotnēji tukšu saturu.
            WS_CHILD | WS_BORDER | WS_VSCROLL | ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL, // ļauj parādīt vairākas rindas un ritināt tekstu, bet neļauj to labot.
            110, 175, 580, 280, // nosaka rezultātu lauka atrašanās vietu un izmēru.
            hwnd, NULL, NULL, NULL // piesaista rezultātu lauku spēles logam.
        );

        SendMessageA(scoresText, WM_SETFONT, (WPARAM)smallFont, TRUE); // piešķir rezultātu sarakstam mazāku fontu.

        scoresBackButton = CreateButton(hwnd, "Back to Main Menu", BTN_SCORES_BACK, 250, 475, 300, 45); // izveido pogu atgriešanai galvenajā izvēlnē.

        ShowMainMenu(); // parāda galveno izvēlni pēc visu elementu izveides.

        break; // beidz šī notikuma apstrādi.

    case WM_COMMAND: // izpilda šo daļu, kad lietotājs nospiež kādu pogu.
        switch (LOWORD(wParam)) { // nosaka, kura poga ir nospiesta.

        case BTN_PLAY: // ja nospiesta play poga.
            ShowNameScreen(); // pāriet uz vārda ievadīšanas ekrānu.
            break; // beidz šīs pogas darbību.

        case BTN_SCORES: // ja nospiesta my scores poga.
            ShowScores(); // parāda iepriekšējos spēles rezultātus.
            break; // beidz šīs pogas darbību.

        case BTN_EXIT: // ja nospiesta exit poga.
            DestroyWindow(hwnd); // aizver spēles logu.
            break; // beidz šīs pogas darbību.

        case BTN_CONTINUE: // ja nospiesta continue poga.
            CheckName(hwnd); // pārbauda ievadīto spēlētāja vārdu.
            break; // beidz šīs pogas darbību.

        case BTN_BACK: // ja nospiesta back poga.
            ShowMainMenu(); // atgriežas galvenajā izvēlnē.
            break; // beidz šīs pogas darbību.

        case BTN_SUBMIT: // ja nospiesta submit answer poga.
            CheckAnswer(hwnd); // pārbauda spēlētāja atbildi.
            break; // beidz šīs pogas darbību.

        case BTN_NEXT: // ja nospiesta next question poga.
            NextQuestion(); // pāriet uz nākamo jautājumu.
            break; // beidz šīs pogas darbību.

        case BTN_RESTART: // ja nospiesta play again poga.
            StartGame(); // sāk jaunu spēli.
            break; // beidz šīs pogas darbību.

        case BTN_HOME: // ja nospiesta main menu poga.
            ShowMainMenu(); // atgriežas galvenajā izvēlnē.
            break; // beidz šīs pogas darbību.

        case BTN_SCORES_BACK: // ja nospiesta rezultātu ekrāna atgriešanās poga.
            ShowMainMenu(); // atgriežas galvenajā izvēlnē.
            break; // beidz šīs pogas darbību.
        }

        break; // beidz pogu notikumu apstrādi.

    case WM_CTLCOLORSTATIC: // maina teksta elementu izskatu.
        SetTextColor((HDC)wParam, TEXT_COLOR); // nosaka teksta krāsu.
        SetBkMode((HDC)wParam, TRANSPARENT); // padara teksta fonu caurspīdīgu.

        return (LRESULT)backgroundBrush; // izmanto spēles fona krāsu.

    case WM_DESTROY: // izpilda šo daļu, kad spēles logs tiek aizvērts.

        // izslēdz audio bibliotēku
        if (audioReady) { // pārbauda, vai skaņu sistēma darbojas.
            ma_engine_uninit(&audioEngine); // atbrīvo audio bibliotēkas izmantotos resursus.
            audioReady = false; // atzīmē, ka skaņu sistēma vairs nedarbojas.
        }

        DeleteObject(titleFont); // atbrīvo virsraksta fonta resursus.
        DeleteObject(normalFont); // atbrīvo parastā fonta resursus.
        DeleteObject(smallFont); // atbrīvo mazā fonta resursus.
        DeleteObject(backgroundBrush); // atbrīvo fona krāsas resursus.

        PostQuitMessage(0); // paziņo programmai, ka tās darbība ir jābeidz.

        break; // beidz loga aizvēršanas apstrādi.

    default: // ja notikums nav kāds no iepriekš norādītajiem.
        return DefWindowProcA(hwnd, message, wParam, lParam); // nodod notikuma apstrādi Windows sistēmai.
    }

    return 0; // norāda, ka notikums ir apstrādāts.
}

// ai palīdzība: winapi notikumu apstrāde ir sarežģītāka daļa, jo programmai jānosaka, kā reaģēt uz katru pogas nospiešanu un loga notikumu. izmantoju palīdzību, lai pareizi sasaistītu pogu numurus ar attiecīgajām funkcijām.


//GALVENA FUNKCIJA

int WINAPI WinMain(HINSTANCE hThisInstance, HINSTANCE hPrevInstance, LPSTR lpszArgument, int nFunsterStil) { // galvenā programmas funkcija, kas nodrošina spēles palaišanu.

    // nejaušo skaitļu sākums
    srand((unsigned)time(NULL)); // izmanto pašreizējo laiku, lai katrā spēlē izvēlētos citus nejaušus skaitļus.

    // ieslēdz audio bibliotēku
    if (ma_engine_init(NULL, &audioEngine) == MA_SUCCESS) { // pārbauda, vai audio sistēmu izdevās palaist.
        audioReady = true; // atļauj spēlē atskaņot skaņas.
    }
    else { // ja audio sistēmu neizdodas palaist.
        MessageBoxA(NULL, "Audio could not be initialized!", "BookWorm", MB_OK | MB_ICONWARNING); // parāda brīdinājumu par skaņas problēmu.
    }

    backgroundBrush = CreateSolidBrush(PINK_BG); // izveido spēles loga rozā fona krāsu.

    // loga klases sagatavošana
    WNDCLASSEXA wincl; // saglabā visus spēles loga pamatiestatījumus.

    wincl.hInstance = hThisInstance; // norāda pašreizējo programmas instanci.
    wincl.lpszClassName = "BookWormWindow"; // piešķir spēles loga klasei nosaukumu.
    wincl.lpfnWndProc = WindowProcedure; // nosaka funkciju, kas apstrādā loga notikumus.
    wincl.style = CS_DBLCLKS; // ļauj programmai uztvert dubultklikšķus.
    wincl.cbSize = sizeof(WNDCLASSEXA); // nosaka loga klases datu izmēru.
    wincl.hIcon = LoadIcon(NULL, IDI_APPLICATION); // izmanto standarta programmas ikonu.
    wincl.hIconSm = LoadIcon(NULL, IDI_APPLICATION); // izmanto standarta mazo ikonu.
    wincl.hCursor = LoadCursor(NULL, IDC_ARROW); // nosaka parasto peles bultiņu.
    wincl.lpszMenuName = NULL; // norāda, ka logam nav atsevišķas izvēlnes joslas.
    wincl.cbClsExtra = 0; // neizmanto papildu vietu loga klasei.
    wincl.cbWndExtra = 0; // neizmanto papildu vietu logam.
    wincl.hbrBackground = backgroundBrush; // nosaka spēles loga fona krāsu.

    if (!RegisterClassExA(&wincl)) { // reģistrē loga klasi, lai varētu izveidot spēles logu.
        if (audioReady) // pārbauda, vai audio sistēma darbojas.
            ma_engine_uninit(&audioEngine); // atbrīvo audio resursus, ja tie tika izmantoti.

        DeleteObject(backgroundBrush); // atbrīvo fona krāsas resursus.

        return 0; // pārtrauc programmas darbību, ja loga klasi neizdevās reģistrēt.
    }

    // loga izveide
    HWND hwnd = CreateWindowExA( // izveido spēles galveno logu.
        0, // izmanto noklusējuma papildu iestatījumus.
        "BookWormWindow", // norāda izveidotās loga klases nosaukumu.
        "BookWorm - The Reading Game", // nosaka tekstu loga augšējā joslā.
        WS_OVERLAPPEDWINDOW & ~WS_MAXIMIZEBOX, // izveido parastu logu bez maksimizēšanas iespējas.
        CW_USEDEFAULT, CW_USEDEFAULT, // ļauj Windows izvēlēties loga sākuma atrašanās vietu.
        800, 570, // nosaka loga platumu un augstumu.
        HWND_DESKTOP, NULL, hThisInstance, NULL // nosaka loga saistību ar darbvirsmu un pārējos iestatījumus.
    );

    if (hwnd == NULL) { // pārbauda, vai spēles logu izdevās izveidot.
        if (audioReady) // pārbauda, vai audio sistēma darbojas.
            ma_engine_uninit(&audioEngine); // atbrīvo audio resursus.

        DeleteObject(backgroundBrush); // atbrīvo fona krāsas resursus.

        return 0; // pārtrauc programmas darbību, ja logu neizdevās izveidot.
    }

    ShowWindow(hwnd, nFunsterStil); // parāda spēles galveno logu.

    // notikumu cikls
    MSG messages; // saglabā informāciju par notikumiem spēles logā.

    while (GetMessageA(&messages, NULL, 0, 0)) { // turpina apstrādāt notikumus, kamēr spēle darbojas.
        TranslateMessage(&messages); // apstrādā tastatūras ievadītos simbolus.
        DispatchMessageA(&messages); // nosūta notikumus funkcijai WindowProcedure.
    }

    return (int)messages.wParam; // pabeidz programmas darbību un atgriež beigu vērtību.
}

// ai palīdzība: izmantoju ai palīdzību, lai labāk saprastu WinMain un notikumu cikla darbību, jo šī ir WinAPI programmas palaišanas un loga pārvaldīšanas daļa.