#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <sstream>
#include <map>
#include <vector>
#include <cstdlib>

namespace {

constexpr int HAKIMI_GAIN = 114514;  // 网络梗数值 不是真实数量
constexpr auto EOF_RETRY = std::chrono::milliseconds(100);  // EOF 后稍等再读 避免输入被吞时 CPU 空转

const std::vector<std::pair<std::string, std::string>> LANGUAGES = {
    {"1", "中文"},
    {"2", "English"},
    {"3", "日本語"},
    {"4", "Français"},
    {"5", "Deutsch"},
    {"6", "Español"},
    {"7", "العربية"},
};

// 七语言文案表 一种语言一段 加一句文案只改这里
const std::map<std::string, std::map<std::string, std::string>> TEXTS = {
    {"中文", {
        {"menu.title", "请选择功能："},
        {"menu.add", "1) hakimi 加法小程序"},
        {"menu.echo", "2) hakimi学你说话"},
        {"menu.exit", "3) 退出 (或 输入 q)"},
        {"menu.input", "输入选项编号并回车："},
        {"add.prompt", "告诉我你有多少个hakimi? "},
        {"add.give", "现在你太有hakimi了 我给你114514个"},
        {"add.prefix", "所以你有"},
        {"add.suffix", "个hakimi了"},
        {"add.sign", "智障hakimi小程序 by卢本伟 去吧小子"},
        {"add.pause", "按回车返回主菜单..."},
        {"echo.intro", "我学你说话（输入内容将被回显）。输入 \":q\" 或 \"exit\" 或单独的 \"q\" 返回主菜单。"},
        {"echo.back", "返回主菜单..."},
        {"bye", "退出程序..."},
        {"invalid", "无效选项，请重试。"},
    }},
    {"English", {
        {"menu.title", "Please select a function:"},
        {"menu.add", "1) hakimi addition program"},
        {"menu.echo", "2) hakimi repeats what you say"},
        {"menu.exit", "3) Exit (or type q)"},
        {"menu.input", "Enter the option number and press Enter:"},
        {"add.prompt", "Tell me how many hakimi do you have? "},
        {"add.give", "Now you have too many hakimi, I give you 114514 more"},
        {"add.prefix", "So now you have "},
        {"add.suffix", " hakimi"},
        {"add.sign", "Stupid hakimi program by Lu Benwei, go ahead kid"},
        {"add.pause", "Press Enter to return to the main menu..."},
        {"echo.intro", "I will repeat what you say. Type \":q\", \"exit\" or \"q\" to return to the main menu."},
        {"echo.back", "Returning to the main menu..."},
        {"bye", "Exiting the program..."},
        {"invalid", "Invalid option, please try again."},
    }},
    {"日本語", {
        {"menu.title", "機能を選択してください："},
        {"menu.add", "1) hakimi 加算プログラム"},
        {"menu.echo", "2) hakimiがあなたの言葉を繰り返します"},
        {"menu.exit", "3) 終了 (または q を入力)"},
        {"menu.input", "オプション番号を入力してEnterキーを押してください："},
        {"add.prompt", "あなたは何個のhakimiを持っていますか？ "},
        {"add.give", "今、あなたはたくさんのhakimiを持っています。114514個をあげます。"},
        {"add.prefix", "だから今、あなたは "},
        {"add.suffix", " 個のhakimiを持っています。"},
        {"add.sign", "馬鹿なhakimiプログラム by ルーベンウェイ 行け少年"},
        {"add.pause", "Enterキーを押してメインメニューに戻ります..."},
        {"echo.intro", "私はあなたの言葉を繰り返します。\":q\"、\"exit\"、または\"q\"を入力してメインメニューに戻ります。"},
        {"echo.back", "メインメニューに戻ります..."},
        {"bye", "プログラムを終了します..."},
        {"invalid", "無効なオプションです。もう一度お試しください。"},
    }},
    {"Français", {
        {"menu.title", "Veuillez sélectionner une fonction :"},
        {"menu.add", "1) Programme d'addition hakimi"},
        {"menu.echo", "2) hakimi répète ce que vous dites"},
        {"menu.exit", "3) Quitter (ou tapez q)"},
        {"menu.input", "Entrez le numéro de l'option et appuyez sur Entrée :"},
        {"add.prompt", "Combien de hakimi avez-vous ? "},
        {"add.give", "Maintenant, vous avez trop de hakimi, je vous en donne 114514 de plus."},
        {"add.prefix", "Donc maintenant, vous avez "},
        {"add.suffix", " hakimi."},
        {"add.sign", "Programme stupide de hakimi par Lu Benwei, vas-y gamin"},
        {"add.pause", "Appuyez sur Entrée pour revenir au menu principal..."},
        {"echo.intro", "Je vais répéter ce que vous dites. Tapez \":q\", \"exit\" ou \"q\" pour revenir au menu principal."},
        {"echo.back", "Retour au menu principal..."},
        {"bye", "Quitter le programme..."},
        {"invalid", "Option invalide, veuillez réessayer."},
    }},
    {"Deutsch", {
        {"menu.title", "Bitte wählen Sie eine Funktion:"},
        {"menu.add", "1) hakimi Additionsprogramm"},
        {"menu.echo", "2) hakimi wiederholt, was Sie sagen"},
        {"menu.exit", "3) Beenden (oder geben Sie q ein)"},
        {"menu.input", "Geben Sie die Optionsnummer ein und drücken Sie die Eingabetaste:"},
        {"add.prompt", "Wie viele hakimi haben Sie? "},
        {"add.give", "Jetzt haben Sie zu viele hakimi, ich gebe Ihnen 114514 mehr."},
        {"add.prefix", "Also haben Sie jetzt "},
        {"add.suffix", " hakimi."},
        {"add.sign", "Dummes hakimi-Programm von Lu Benwei, los geht's, Junge"},
        {"add.pause", "Drücken Sie die Eingabetaste, um zum Hauptmenü zurückzukehren..."},
        {"echo.intro", "Ich werde wiederholen, was Sie sagen. Geben Sie \":q\", \"exit\" oder \"q\" ein, um zum Hauptmenü zurückzukehren."},
        {"echo.back", "Zurück zum Hauptmenü..."},
        {"bye", "Programm wird beendet..."},
        {"invalid", "Ungültige Option, bitte versuchen Sie es erneut."},
    }},
    {"Español", {
        {"menu.title", "Por favor seleccione una función:"},
        {"menu.add", "1) Programa de suma de hakimi"},
        {"menu.echo", "2) hakimi repite lo que dices"},
        {"menu.exit", "3) Salir (o escriba q)"},
        {"menu.input", "Ingrese el número de opción y presione Enter:"},
        {"add.prompt", "¿Cuántos hakimi tienes? "},
        {"add.give", "Ahora tienes demasiados hakimi, te doy 114514 más."},
        {"add.prefix", "Así que ahora tienes "},
        {"add.suffix", " hakimi."},
        {"add.sign", "Programa estúpido de hakimi por Lu Benwei, adelante chico"},
        {"add.pause", "Presiona Enter para regresar al menú principal..."},
        {"echo.intro", "Repetiré lo que digas. Escribe \":q\", \"exit\" o \"q\" para regresar al menú principal."},
        {"echo.back", "Regresando al menú principal..."},
        {"bye", "Saliendo del programa..."},
        {"invalid", "Opción no válida, inténtalo de nuevo."},
    }},
    {"العربية", {
        {"menu.title", "يرجى اختيار وظيفة:"},
        {"menu.add", "1) برنامج جمع hakimi"},
        {"menu.echo", "2) hakimi يكرر ما تقوله"},
        {"menu.exit", "3) خروج (أو اكتب q)"},
        {"menu.input", "أدخل رقم الخيار واضغط Enter:"},
        {"add.prompt", "كم عدد hakimi لديك؟ "},
        {"add.give", "الآن لديك الكثير من hakimi، سأعطيك 114514 أخرى."},
        {"add.prefix", "لذا الآن لديك "},
        {"add.suffix", " hakimi."},
        {"add.sign", "برنامج hakimi الغبي بواسطة لو بن وي، انطلق يا صغير"},
        {"add.pause", "اضغط Enter للعودة إلى القائمة الرئيسية..."},
        {"echo.intro", "سأكرر ما تقوله. اكتب \":q\" أو \"exit\" أو \"q\" للعودة إلى القائمة الرئيسية."},
        {"echo.back", "العودة إلى القائمة الرئيسية..."},
        {"bye", "جارٍ إنهاء البرنامج..."},
        {"invalid", "خيار غير صالح، حاول مرة أخرى."},
    }},
};

// 取词 找不到就回落到中文 保证界面不会空着
const std::string& text(const std::string& language, const char* key) {
    auto lang = TEXTS.find(language);
    if (lang == TEXTS.end()) {
        lang = TEXTS.find("中文");
    }
    auto item = lang->second.find(key);
    if (item != lang->second.end()) {
        return item->second;
    }
    return TEXTS.at("中文").at(key);
}

}  // namespace

int readIntFromLine(const std::string& prompt)
{
    using namespace std;
    string line;
    int value;
    for (;;)
    {
        cout << prompt << flush;
        if (!getline(cin, line))
        {
            if (cin.eof())
                std::exit(1);
            cin.clear();
            this_thread::sleep_for(EOF_RETRY);
            continue;
        }
        stringstream ss(line);
        if (ss >> value)
        {
            string rest;
            if (!(ss >> rest))
                return value;
        }

        cout << "输入无效，请输入一个整数。" << endl;
    }
}

std::string chooseLanguage() {
    using namespace std;
    cout << "请选择语言:" << endl;
    for (const auto& item : LANGUAGES) {
        cout << item.first << ") " << item.second << endl;
    }

    string langChoice;
    while (true) {
        cout << "输入选项编号并回车: " << flush;
        if (!getline(cin, langChoice)) {
            if (cin.eof())
                std::exit(1);
            cin.clear();
            this_thread::sleep_for(EOF_RETRY);
            continue;
        }
        for (const auto& item : LANGUAGES) {
            if (item.first == langChoice) {
                return item.second;
            }
        }
        cout << "无效选项，请重试。" << endl;
    }
}

int main(void)
{
    using namespace std;

    string language = chooseLanguage();

    for (;;) {
        cout << "======================" << endl;
        cout << text(language, "menu.title") << endl;
        cout << text(language, "menu.add") << endl;
        cout << text(language, "menu.echo") << endl;
        cout << text(language, "menu.exit") << endl;
        // 署名与联系方式按仓库历史保留 统一署名以 LICENSE 为准
        cout << "by 卢本伟" << endl;
        cout << "qq 3178644407" << endl;

        string choice;
        if (!getline(cin, choice)) {
            if (cin.eof())
                break;
            cin.clear();
            this_thread::sleep_for(EOF_RETRY);
            continue;
        }
        auto trim = [](string& s) {
            size_t a = s.find_first_not_of(" \t\r\n");
            size_t b = s.find_last_not_of(" \t\r\n");
            if (a == string::npos) { s.clear(); return; }
            s = s.substr(a, b - a + 1);
        };
        trim(choice);

        if (choice == "1") {
            long long hakimi = readIntFromLine(text(language, "add.prompt"));
            cout << text(language, "add.give") << endl;
            hakimi = HAKIMI_GAIN + hakimi;  // 114514 是梗 不是业务值 用 long long 防溢出
            cout << text(language, "add.prefix") << hakimi << text(language, "add.suffix") << endl;
            // 梗文案里的署名同样按历史保留
            cout << text(language, "add.sign") << endl;
            cout << text(language, "add.pause") << endl;
            string tmp;
            getline(cin, tmp);
        }
        else if (choice == "2") {
            cout << text(language, "echo.intro") << endl;
            for (;;) {
                cout << "> " << flush;
                string line;
                if (!getline(cin, line)) {
                    if (cin.eof())
                        break;
                    cin.clear();
                    this_thread::sleep_for(EOF_RETRY);
                    continue;
                }

                string t = line;
                trim(t);
                if (t == ":q" || t == "exit" || t == "q" || t == "Q") {
                    cout << text(language, "echo.back") << endl;
                    break;
                }

                cout << line << endl;
            }
        }
        else if (choice == "3" || choice == "q" || choice == "Q") {
            cout << text(language, "bye") << endl;
            break;
        }
        else {
            cout << text(language, "invalid") << endl;
        }
    }

    return 0;  // 退出码 0 早先返回 114514 在 POSIX 上会被截成 82 像崩溃码
}
