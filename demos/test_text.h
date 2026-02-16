//
// Created by agmui on 2/3/26.
//

#ifndef TEXT_RENDERING_TEST_TEXT_H
#define TEXT_RENDERING_TEST_TEXT_H

#include <wchar.h>

const wchar_t lorem_ipsum[] =
        L"Lorem ipsum dolor sit amet. Et debitis ullam sed quia totam id exercitationem reprehenderit et veritatis excepturi a nihil cupiditate a dolores nemo. Qui molestiae saepe nam earum accusantium sit deserunt illum et repellendus perspiciatis et Quis consequatur ut voluptatem dignissimos.\n"
        "Et dolorem officia ea officia quia qui quaerat consequatur ut facere ipsa At ipsam quasi ut optio quasi. Qui optio laborum sit galisum commodi eos nihil necessitatibus et debitis unde?\n"
        "Sit itaque omnis ea nihil sint in iste odit et repellat accusamus in veniam dolores et ipsa dolore qui sapiente nostrum. Ad corporis aliquid aut rerum dolore et voluptas quidem aut fuga sunt est doloremque perferendis eos sapiente voluptates qui incidunt autem. Nam dolorem tempora est voluptas quam et omnis vitae est delectus impedit qui tempore accusantium ex doloribus harum eum molestiae quisquam.";

// ====== Pangrams ======
const wchar_t quick_brown_fox[] = L"A quick brown fox jumps over the lazy dog";
const wchar_t mr_jock[] = L"Mr. Jock, TV quiz PhD, bags few lynx.";
const wchar_t packed_my_box[] = L"Pack my box with five dozen liquor jugs.";
const wchar_t five_boxing_wiz[] = L"The five boxing wizards jump quickly.";

//pangrams from other languages: https://clagnut.com/blog/2380#English_phonetic_pangrams
const wchar_t Al_Farahidi_poem[] = L"صِف خَلقَ خَودِ كَمِثلِ الشَمسِ إِذ بَزَغَت — يَحظى الضَجيعُ بِها نَجلاءَ مِعطارِ";
const wchar_t bulgarian[] = L"Ах чудна българска земьо, полюшвай цъфтящи жита.";
const wchar_t Li_Bai_poem[] =
        L"床前明月光，\n"
        "疑是地上霜。\n"
        "举头望明月，\n"
        "低头思故乡。";

// ====== emotocons ======
const wchar_t shrug[] = L" ¯\\_(ツ)_/¯";
const wchar_t lenny_face[] = L"( ͡° ͜ʖ ͡°)";
const wchar_t stare[] = L"ಠ_ಠ";
const wchar_t bear[] = L"ʕ •ᴥ•ʔ ";
const wchar_t table_flip[] = L"(╯°□°)╯︵ ┻━┻";
const wchar_t yelling[] = L"（ ´Д｀）";
const wchar_t unforeseen[] = L"(ﾟдﾟ)";

// ====== ascii art ======
const wchar_t cowsay[] = L" _____________\n"
        "< hello world >\n"
        " -------------\n"
        "        \\   ^__^\n"
        "         \\  (oo)\\_______\n"
        "            (__)\\       )\\/\\\n"
        "                ||----w |\n"
        "                ||     ||";

//TODO: make animated
const wchar_t roflcopter[] = L" ROFL:ROFL:ROFL:ROFL\n"
        "         _^___\n"
        " L    __/   [] \\\n"
        "LOL===__        \\\n"
        " L      \\________]\n"
        "         I   I\n"
        "        --------/";

const wchar_t spoopy[] = L"\n"
        "▒▒▒░░░░░░░░░░▄▐░░░░\n"
        "▒░░░░░░▄▄▄░░▄██▄░░░\n"
        "░░░░░░▐▀█▀▌░░░░▀█▄░\n"
        "░░░░░░▐█▄█▌░░░░░░▀█▄\n"
        "░░░░░░░▀▄▀░░░▄▄▄▄▄▀▀\n"
        "░░░░░▄▄▄██▀▀▀▀░░░░░\n"
        "░░░░█▀▄▄▄█░▀▀░░░░░░\n"
        "░░░░▌░▄▄▄▐▌▀▀▀░░░░░\n"
        "░▄░▐░░░▄▄░█░▀▀░░░░░\n"
        "░▀█▌░░░▄░▀█▀░▀░░░░░\n"
        "░░░░░░░░▄▄▐▌▄▄░░░░░\n"
        "░░░░░░░░▀███▀█░▄░░░\n"
        "░░░░░░░▐▌▀▄▀▄▀▐▄░░░\n"
        "░░░░░░░▐▀░░░░░░▐▌░░\n"
        "░░░░░░░█░░░░░░░░█░░\n"
        "░░░░░░▐▌░░░░░░░░░█░ ";

#endif //TEXT_RENDERING_TEST_TEXT_H
