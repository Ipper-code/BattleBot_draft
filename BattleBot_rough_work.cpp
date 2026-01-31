#include <bits/stdc++.h>
using namespace std;

struct Player {
    int id;
    string name;
    int water_req;
    int salary;
    int health;
    int balance;
    int no_water_days;
};

int main() {
// Round 0: Initialization
    int my_player_id;
    cin >> my_player_id;
    vector<Player> players(5);
    for (int i = 0; i < 5; i++) {
        cin >> players[i].id >> players[i].name
        >> players[i].water_req >> players[i].salary;
    }
// Main game loop
    for (int round = 1; round <= 20; round++) {
        int water_supply;
        cin >> round >> water_supply;
// Read player statuses
        for (int i = 0; i < 5; i++) {
            cin >> players[i].id >> players[i].health
            >> players[i].balance >> players[i].no_water_days;
        }
// Read previous bids (from round 2 onwards)
        if (round >= 2) {
            vector<int> prev_bids(5);
            vector<int> water_reqs(5);
            for (int i = 0; i < 5; i++) {
                int pid;
                cin >> pid >> prev_bids[i] >> water_reqs[i];
            }
        }
/* YOUR STRATEGY HERE */
        // ---------------- STRATEGY START ----------------

// 1. Identify myself
        Player me;
        for (int i = 0; i < 5; i++) {
            if (players[i].id == my_player_id) {
                me = players[i];
                break;
            }
        }

// Safety check
        if (me.health <= 0) {
            cout << 0 << endl;
            continue;
        }

// 2. Compute urgency
// urgency = min(100, ((k + 1) / h) * 100)
        double urgency = ((double)(me.no_water_days + 1) / (double)me.health) * 100.0;
        if (urgency > 100.0) urgency = 100.0;
        double u = urgency / 100.0;

// 3. Determine environment (others' desperation)
        int desperate_count = 0;
        for (int i = 0; i < 5; i++) {
            if (players[i].id == my_player_id) continue;
            if (players[i].health <= 4 || players[i].no_water_days >= 1) {
                desperate_count++;
            }
        }

        double environment;
        if (desperate_count <= 1)
            environment = 0.0;        // CALM
        else if (desperate_count == 2)
            environment = 0.5;        // CONTESTED
        else
            environment = 1.0;        // TENSE / BLOODFIGHT

// 4. Determine scarcity
        double scarcity_weight;
        if (water_supply >= 10 && water_supply <= 23)
            scarcity_weight = 1.0;    // SCARCE
        else if (water_supply >= 24 && water_supply <= 40)
            scarcity_weight = 0.5;    // MEDIUM
        else
            scarcity_weight = 0.0;    // ABUNDANT

// 5. Unit cost % lookup
        double unit_cost;
        if (me.name == "Bob") unit_cost = 12.0;
        else if (me.name == "Alex") unit_cost = 11.4;
        else if (me.name == "Cindy") unit_cost = 10.0;
        else if (me.name == "Eric") unit_cost = 10.0;
        else if (me.name == "David") unit_cost = 9.1;
        else unit_cost = 10.0; // safe default

// 6. Player multiplier
        double inefficiency = (unit_cost - 9.1) / 9.1;
        if (inefficiency < 0) inefficiency = 0; // safety
        double player_multiplier = 1.0 - 0.18 * inefficiency;

// 7. Pressure calculation
        double pressure =
        0.5 * u +
        0.3 * environment +
        0.2 * scarcity_weight;

        if (pressure > 1.0) pressure = 1.0;
        if (pressure < 0.0) pressure = 0.0;

// 8. Pressure → bid fraction
        double base_bid_fraction = pow(pressure, 1.5);

// 9. Compute normal bid
        double bid_double = me.balance * base_bid_fraction * player_multiplier;

// 10. ALL-IN rule (ONLY hard guardrail)
        if (u >= 0.8 && environment >= 0.5 && water_supply <= 40) {
            bid_double = me.balance;
        }

// 11. Final safety clamps
        if (bid_double < 0) bid_double = 0;
        if (bid_double > me.balance) bid_double = me.balance;

        int my_bid = (int)bid_double;

// Output bid
        cout << my_bid << endl;
        cout.flush();

// ---------------- STRATEGY END ----------------

// Output bid
        cout << my_bid << endl;
        cout.flush();
    }
return 0;
}