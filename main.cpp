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

void test_at_least_two_alive() {
    std::cout << "Unit Testing 1: at_least_two_alive()\n";

    assert(at_least_two_alive(true,  true,  true));
    assert(at_least_two_alive(false, true,  true));
    assert(at_least_two_alive(true,  false, true));
    assert(at_least_two_alive(true,  true,  false));

    assert(!at_least_two_alive(false, false, true));
    assert(!at_least_two_alive(false, true,  false));
    assert(!at_least_two_alive(true,  false, false));
    assert(!at_least_two_alive(false, false, false));

    std::cout << "All 8 cases passed.\n";
}

void test_Aaron_shoots1() {
    std::cout << "Unit Testing 2: Aaron_shoots1()\n";

    bool charlieWasHit = false;
    bool bobWasHit = false;

    // Repeat each case because Aaron can miss.
    for (int i = 0; i < 100; ++i) {
        // Both alive: Aaron targets Charlie, so Bob stays alive.
        bool bobAlive = true;
        bool charlieAlive = true;
        Aaron_shoots1(bobAlive, charlieAlive);
        assert(bobAlive);
        charlieWasHit = charlieWasHit || !charlieAlive;

        // Only Charlie alive: Bob stays out.
        bobAlive = false;
        charlieAlive = true;
        Aaron_shoots1(bobAlive, charlieAlive);
        assert(!bobAlive);

        // Only Bob alive: Aaron targets Bob, and Charlie stays out.
        bobAlive = true;
        charlieAlive = false;
        Aaron_shoots1(bobAlive, charlieAlive);
        assert(!charlieAlive);
        bobWasHit = bobWasHit || !bobAlive;
    }

    // Check that Aaron hit each target at least once.
    assert(charlieWasHit);
    assert(bobWasHit);
    std::cout << "All 3 cases passed.\n";
}

void test_Bob_shoots() {
    std::cout << "Unit Testing 3: Bob_shoots()\n";

    bool hitCharlieWithBothAlive = false;
    bool hitCharlieAlone = false;
    bool hitAaronAlone = false;

    // Repeat each case because Bob can miss.
    for (int i = 0; i < 100; ++i) {
        // Both alive: Bob targets Charlie and leaves Aaron alone.
        bool aaronAlive = true;
        bool charlieAlive = true;
        Bob_shoots(aaronAlive, charlieAlive);
        assert(aaronAlive);
        hitCharlieWithBothAlive = hitCharlieWithBothAlive || !charlieAlive;

        // Only Charlie alive: Bob can hit Charlie.
        aaronAlive = false;
        charlieAlive = true;
        Bob_shoots(aaronAlive, charlieAlive);
        assert(!aaronAlive);
        hitCharlieAlone = hitCharlieAlone || !charlieAlive;

        // Only Aaron alive: Bob can hit Aaron.
        aaronAlive = true;
        charlieAlive = false;
        Bob_shoots(aaronAlive, charlieAlive);
        assert(!charlieAlive);
        hitAaronAlone = hitAaronAlone || !aaronAlive;
    }

    // Make sure Bob landed at least one hit in each case.
    assert(hitCharlieWithBothAlive);
    assert(hitCharlieAlone);
    assert(hitAaronAlone);
    std::cout << "All 3 cases passed.\n";
}

void test_Charlie_shoots() {
    std::cout << "Unit Testing 4: Charlie_shoots()\n";

    // Both alive: Charlie hits Bob.
    bool aaronAlive = true;
    bool bobAlive = true;
    Charlie_shoots(aaronAlive, bobAlive);
    assert(aaronAlive && !bobAlive);

    // Only Bob alive: Charlie hits Bob.
    aaronAlive = false;
    bobAlive = true;
    Charlie_shoots(aaronAlive, bobAlive);
    assert(!aaronAlive && !bobAlive);

    // Only Aaron alive: Charlie hits Aaron.
    aaronAlive = true;
    bobAlive = false;
    Charlie_shoots(aaronAlive, bobAlive);
    assert(!aaronAlive && !bobAlive);

    std::cout << "All 3 cases passed.\n";
}

void test_Aaron_shoots2() {
    std::cout << "Unit Testing 5: Aaron_shoots2()\n";

    bool charlieWasHit = false;
    bool bobWasHit = false;

    // Repeat each case because regular shots can miss.
    for (int i = 0; i < 100; ++i) {
        // Both alive: Aaron misses on purpose.
        bool bobAlive = true;
        bool charlieAlive = true;
        Aaron_shoots2(bobAlive, charlieAlive);
        assert(bobAlive && charlieAlive);

        // Only Charlie alive: Aaron can hit Charlie.
        bobAlive = false;
        charlieAlive = true;
        Aaron_shoots2(bobAlive, charlieAlive);
        assert(!bobAlive);
        charlieWasHit = charlieWasHit || !charlieAlive;

        // Only Bob alive: Aaron can hit Bob.
        bobAlive = true;
        charlieAlive = false;
        Aaron_shoots2(bobAlive, charlieAlive);
        assert(!charlieAlive);
        bobWasHit = bobWasHit || !bobAlive;
    }

    // Check that Aaron hit each opponent at least once.
    assert(charlieWasHit);
    assert(bobWasHit);
    std::cout << "All 3 cases passed.\n";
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
