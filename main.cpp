#include <iostream>
#include <stdlib.h>
#include <assert.h>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <string>

// Constants all four required. 
const int aaron_accuracy = 33;
const int bob_accuracy = 50; 
const int charlie_accuracy = 100;
const int num_runs = 10000;

// Seed rng using time -- see examples pdf. 
void init_rng(){
    srand(time(0));
    return;
}
// Returns an int in the range 0 to 99
int get_rand_num_100(){
    return rand()%100;
}
// Returns a percent calculated from a top (numerator) and a bottom (denominator), both ints. Converts into a string with two decimal points. 
std::string format_to_percent(int top,int bottom){
    double top_float = static_cast<double>(top) ;
    double bottom_float = static_cast<double>(bottom);
    double pct = top_float / bottom_float * 100;
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << pct << "%";
    return out.str();
}
/* Input: A_alive indicates whether Aaron is alive 
* B_alive indicates whether Bob is alive 
* C_alive indicates whether Charlie is alive 
* Return: true if at least two are alive
* otherwise return false 
*/
bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive) {
    if(A_alive && B_alive || B_alive && C_alive || A_alive && C_alive){
        return true;
    }
    else {
        return false;
    }
}

/* Strategy 1: Use call by reference
* Input: B_alive indicates whether Bob alive or dead
* C_alive indicates whether Charlie is alive or dead
* Return: Change B_alive into false if Bob is killed.
* Change C_alive into false if Charlie is killed.
*/
void Aaron_shoots1(bool& B_alive, bool& C_alive) {
    if (C_alive){
        if (get_rand_num_100() < aaron_accuracy){
            // Hit
            C_alive = false;
            //std::cout << "Aaron shot Charlie." << std::endl;
            return;
        }
        else{
            // Miss
            //std::cout << "Aaron missed Charlie." << std::endl;
            return;
        }
    }
    else {
        if (B_alive){
            if (get_rand_num_100() < aaron_accuracy){
                // Hit
                B_alive = false;
                //std::cout << "Aaron shot Bob." << std::endl;
                return;
            }
            else{
                // Miss
                //std::cout << "Aaron missed Bob." << std::endl;
                return;
            }
        }
        else {
            std::cout << "Aaron had no one to shoot?" << std::endl;
            return;
        }
    }
}

/* Call by reference
* Input: A_alive indicates if Aaron is alive or dead
* C_alive indicates whether Charlie is alive or dead
* Return: Change A_alive into false if Aaron is killed.
* Change C_alive into false if Charlie is killed.
*/
void Bob_shoots(bool& A_alive, bool& C_alive) {
    if (C_alive){
        if (get_rand_num_100() < bob_accuracy){
            // Hit
            C_alive = false;
            //std::cout << "Bob shot Charlie." << std::endl;
            return;
        }
        else{
            // Miss
            //std::cout << "Bob missed Charlie." << std::endl;
            return;
        }
    }
    else {
        if (A_alive){
            if (get_rand_num_100() < bob_accuracy){
                // Hit
                A_alive = false;
                //std::cout << "Bob shot Aaron." << std::endl;
                return;
            }
            else{
                // Miss
                //std::cout << "Bob missed Aaron." << std::endl;
                return;
            }
        }
        else {
            std::cout << "Bob had no one to shoot?" << std::endl;
            return;
        }
    }
}

/* Call by reference
* Input: A_alive indicates if Aaron is alive or dead
* B_alive indicates whether Bob is alive or dead
* Return: Change A_alive into false if Aaron is killed.
* Change B_alive into false if Bob is killed.
*/
void Charlie_shoots(bool& A_alive, bool& B_alive) {
    if (B_alive){
        if (get_rand_num_100() < charlie_accuracy){
            // Hit
            B_alive = false;
            //std::cout << "Charlie shot Bob." << std::endl;
            return;
        }
        else{
            // Miss
            //std::cout << "Charlie missed Bob." << std::endl;
            return;
        }
    }
    else {
        if (A_alive){
            if (get_rand_num_100() < charlie_accuracy){
                // Hit
                A_alive = false;
                //std::cout << "Charlie shot Aaron." << std::endl;
                return;
            }
            else{
                // Miss
                //std::cout << "Charlie missed Aaron." << std::endl;
                return;
            }
        }
        else {
            std::cout << "Charlie had no one to shoot?" << std::endl;
            return;
        }
    }
}

/* Strategy 2: Use call by reference
* Input: B_alive indicates whether Bob alive or dead
* C_alive indicates whether Charlie is alive or dead
* Return: Change B_alive into false if Bob is killed.
* Change C_alive into false if Charlie is killed.
*/
void Aaron_shoots2(bool& B_alive, bool& C_alive) {
    if (B_alive && C_alive){
        // First Shot so miss intentionally.
        //std::cout << "Aaron missed his first shot." << std::endl;
        return;
    }
    else {
        // Not first shot. One is dead.
        if (C_alive){
            if (get_rand_num_100() < aaron_accuracy){
                // Hit
                C_alive = false;
                //std::cout << "Aaron shot Charlie." << std::endl;
                return;
            }
            else{
                // Miss
                //std::cout << "Aaron missed Charlie." << std::endl;
                return;
            }
        }
        else {
            if (B_alive){
                if (get_rand_num_100() < aaron_accuracy){
                    // Hit
                    B_alive = false;
                    //std::cout << "Aaron shot Bob." << std::endl;
                    return;
                }
                else{
                    // Miss
                    //std::cout << "Aaron missed Bob." << std::endl;
                    return;
                }
            }
            else {
                std::cout << "Aaron had no one to shoot?" << std::endl;
                return;
            }
        }
    }
   
}

int sim_round_strategy_one(){
    bool A_alive = true;
    bool B_alive = true;
    bool C_alive = true;
    while (at_least_two_alive(A_alive,B_alive,C_alive)){
        if (A_alive){
            Aaron_shoots1(B_alive,C_alive);
        }
        if (B_alive){
            Bob_shoots(A_alive,C_alive);
        }
        if (C_alive){
            Charlie_shoots(A_alive,B_alive);
        }

    }
    //std::cout << "Round Over." << std::endl;
    if (A_alive){
        //std::cout << "Aaron won." << std::endl;
        return 1;
    }
    if (B_alive){
        //std::cout << "Bob won." << std::endl;
        return 2;
    }
    if (C_alive){
        //std::cout << "Charlie won." << std::endl;
        return 3;
    }
    std::cout << "Error no one won?" << std::endl;
    return 0;
}

int sim_round_strategy_two(){
    bool A_alive = true;
    bool B_alive = true;
    bool C_alive = true;
    while (at_least_two_alive(A_alive,B_alive,C_alive)){
        if (A_alive){
            Aaron_shoots2(B_alive,C_alive);
        }
        if (B_alive){
            Bob_shoots(A_alive,C_alive);
        }
        if (C_alive){
            Charlie_shoots(A_alive,B_alive);
        }

    }
    //std::cout << "Round Over." << std::endl;
    if (A_alive){
        //std::cout << "Aaron won." << std::endl;
        return 1;
    }
    if (B_alive){
        //std::cout << "Bob won." << std::endl;
        return 2;
    }
    if (C_alive){
        //std::cout << "Charlie won." << std::endl;
        return 3;
    }
    std::cout << "Error no one won?" << std::endl;
    return 0;
}

int sim_strategy_one(){
    std::cout << "Strategy 1." << std::endl;
    int Aaron_win_num = 0;
    int Bob_win_num = 0;
    int Charlie_win_num = 0;
    for (int i = 0; i < num_runs; i++) {
        int result = sim_round_strategy_one();
        switch(result){
            case 1:
                Aaron_win_num++;
                break;
            case 2:
                Bob_win_num++;
                break;
            case 3:
                Charlie_win_num++;
                break;
        }
    }
    std::cout << "Aaron won " << Aaron_win_num << " games out of " << num_runs
          << " or " << format_to_percent(Aaron_win_num, num_runs) << '\n';
    std::cout << "Bob won " << Bob_win_num << " games out of " << num_runs
          << " or " << format_to_percent(Bob_win_num, num_runs) << '\n';
    std::cout << "Charlie won " << Charlie_win_num << " games out of " << num_runs
          << " or " << format_to_percent(Charlie_win_num, num_runs) << '\n';
    return Aaron_win_num;
}
int sim_strategy_two(){
    std::cout << "Strategy 2." << std::endl;
    int Aaron_win_num = 0;
    int Bob_win_num = 0;
    int Charlie_win_num = 0;
    for (int i = 0; i < num_runs; i++) {
        int result = sim_round_strategy_two();
        switch(result){
            case 1:
                Aaron_win_num++;
                break;
            case 2:
                Bob_win_num++;
                break;
            case 3:
                Charlie_win_num++;
                break;
        }
    }
    
    std::cout << "Aaron won " << Aaron_win_num << " games out of " << num_runs << " or " << format_to_percent(Aaron_win_num,num_runs) << std::endl;
    std::cout << "Bob won " << Bob_win_num << " games out of " << num_runs << " or " << format_to_percent(Bob_win_num,num_runs) << std::endl;
    std::cout << "Charlie won " << Charlie_win_num << " games out of " << num_runs << " or " << format_to_percent(Charlie_win_num,num_runs) << std::endl;
    return Aaron_win_num;
}

bool random_shot_case_passed(void (*shoot)(bool&, bool&),
                             bool firstAlive, bool secondAlive,
                             bool firstIsTarget) {
    bool sawHit = false;
    bool sawMiss = false;

    // Repeat the same starting case to check both outcomes.
    for (int trial = 0; trial < 100; ++trial) {
        bool first = firstAlive;
        bool second = secondAlive;
        shoot(first, second);

        // The other player's status must stay the same.
        if ((firstIsTarget && second != secondAlive) ||
            (!firstIsTarget && first != firstAlive)) {
            return false;
        }

        bool targetAlive = firstIsTarget ? first : second;
        sawHit = sawHit || !targetAlive;
        sawMiss = sawMiss || targetAlive;
    }

    return sawHit && sawMiss;
}

void test_at_least_two_alive() {
    std::cout << "Unit Testing 1: Function - at_least_two_alive()\n";

    std::cout << "Case 1: Aaron alive, Bob alive, Charlie alive\n";
    assert(at_least_two_alive(true, true, true));
    std::cout << "Case passed ...\n";

    std::cout << "Case 2: Aaron dead, Bob alive, Charlie alive\n";
    assert(at_least_two_alive(false, true, true));
    std::cout << "Case passed ...\n";

    std::cout << "Case 3: Aaron alive, Bob dead, Charlie alive\n";
    assert(at_least_two_alive(true, false, true));
    std::cout << "Case passed ...\n";

    std::cout << "Case 4: Aaron alive, Bob alive, Charlie dead\n";
    assert(at_least_two_alive(true, true, false));
    std::cout << "Case passed ...\n";

    std::cout << "Case 5: Aaron dead, Bob dead, Charlie alive\n";
    assert(!at_least_two_alive(false, false, true));
    std::cout << "Case passed ...\n";

    std::cout << "Case 6: Aaron dead, Bob alive, Charlie dead\n";
    assert(!at_least_two_alive(false, true, false));
    std::cout << "Case passed ...\n";

    std::cout << "Case 7: Aaron alive, Bob dead, Charlie dead\n";
    assert(!at_least_two_alive(true, false, false));
    std::cout << "Case passed ...\n";

    std::cout << "Case 8: Aaron dead, Bob dead, Charlie dead\n";
    assert(!at_least_two_alive(false, false, false));
    std::cout << "Case passed ...\n";
}

void test_Aaron_shoots1() {
    std::cout << "Unit Testing 2: Function - Aaron_shoots1()\n";

    std::cout << "Case 1: Bob alive, Charlie alive. Aaron targets Charlie.\n";
    assert(random_shot_case_passed(Aaron_shoots1, true, true, false));
    std::cout << "Case passed ...\n";

    std::cout << "Case 2: Bob dead, Charlie alive. Aaron targets Charlie.\n";
    assert(random_shot_case_passed(Aaron_shoots1, false, true, false));
    std::cout << "Case passed ...\n";

    std::cout << "Case 3: Bob alive, Charlie dead. Aaron targets Bob.\n";
    assert(random_shot_case_passed(Aaron_shoots1, true, false, true));
    std::cout << "Case passed ...\n";
}

void test_Bob_shoots() {
    std::cout << "Unit Testing 3: Function - Bob_shoots()\n";

    std::cout << "Case 1: Aaron alive, Charlie alive. Bob targets Charlie.\n";
    assert(random_shot_case_passed(Bob_shoots, true, true, false));
    std::cout << "Case passed ...\n";

    std::cout << "Case 2: Aaron dead, Charlie alive. Bob targets Charlie.\n";
    assert(random_shot_case_passed(Bob_shoots, false, true, false));
    std::cout << "Case passed ...\n";

    std::cout << "Case 3: Aaron alive, Charlie dead. Bob targets Aaron.\n";
    assert(random_shot_case_passed(Bob_shoots, true, false, true));
    std::cout << "Case passed ...\n";
}

void test_Charlie_shoots() {
    std::cout << "Unit Testing 4: Function - Charlie_shoots()\n";

    // Charlie always hits, so each case only needs one call.
    std::cout << "Case 1: Aaron alive, Bob alive. Charlie hits Bob.\n";
    bool aaronAlive = true;
    bool bobAlive = true;
    Charlie_shoots(aaronAlive, bobAlive);
    assert(aaronAlive && !bobAlive);
    std::cout << "Case passed ...\n";

    std::cout << "Case 2: Aaron dead, Bob alive. Charlie hits Bob.\n";
    aaronAlive = false;
    bobAlive = true;
    Charlie_shoots(aaronAlive, bobAlive);
    assert(!aaronAlive && !bobAlive);
    std::cout << "Case passed ...\n";

    std::cout << "Case 3: Aaron alive, Bob dead. Charlie hits Aaron.\n";
    aaronAlive = true;
    bobAlive = false;
    Charlie_shoots(aaronAlive, bobAlive);
    assert(!aaronAlive && !bobAlive);
    std::cout << "Case passed ...\n";
}

void test_Aaron_shoots2() {
    std::cout << "Unit Testing 5: Function - Aaron_shoots2()\n";

    std::cout << "Case 1: Bob alive, Charlie alive. Aaron misses on purpose.\n";
    bool bobAlive = true;
    bool charlieAlive = true;
    Aaron_shoots2(bobAlive, charlieAlive);
    assert(bobAlive && charlieAlive);
    std::cout << "Case passed ...\n";

    std::cout << "Case 2: Bob dead, Charlie alive. Aaron targets Charlie.\n";
    assert(random_shot_case_passed(Aaron_shoots2, false, true, false));
    std::cout << "Case passed ...\n";

    std::cout << "Case 3: Bob alive, Charlie dead. Aaron targets Bob.\n";
    assert(random_shot_case_passed(Aaron_shoots2, true, false, true));
    std::cout << "Case passed ...\n";
}

int main(){
    init_rng();
    test_at_least_two_alive();
    test_Aaron_shoots1();
    test_Bob_shoots();
    test_Charlie_shoots();
    test_Aaron_shoots2();
    
    int aaron_one = sim_strategy_one();
    int aaron_two = sim_strategy_two();

    if (aaron_one > aaron_two){
        std::cout << "Strategy 1 is better than Strategy 2" << std::endl;
    }
    else if (aaron_one < aaron_two){
        std::cout << "Strategy 2 is better than Strategy 1" << std::endl;
    }
    else {
        std::cout << "Strategy 1 is better equal to Strategy 2" << std::endl;
    }
    return 0;
}
