#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cmath>
#include <cctype>

using namespace std;

// module 1 constants
const int max_users = 100;
const int max_input_digits = 9;
const int caesar_shift = 3;
const int alphabet_size = 26;
const int digit_count = 10;
const int max_lock_attempts = 3;
const int max_session_attempts = 5;
const int min_pass_len = 8;
const int max_pass_len = 14;
const int min_user_len = 3;
const int max_user_len = 12;
const int min_year = 25;
const int max_year = 30;
const int min_month = 1;
const int max_month = 12;

// module 2 constants
const int code_len = 17;
const int supplier_len = 3;
const int hyphen_1 = 3;
const int hyphen_2 = 7;
const int hyphen_3 = 12;
const int hyphen_4 = 15;
const int num_vaccines = 5;
const int num_fridges = 6;
const string vaccine_names[num_vaccines] = {"BCG", "OPV", "Pentavalent", "Measles", "Tetanus Toxoid (TT)"};
const int doses_per_vial[num_vaccines] = {20, 20, 10, 10, 10};
const string month_names[max_month] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};

// module 3 constants
const int min_day = 1;
const int max_day = 31;

// module 4 and 6 constants
const int months_in_year = 12;
const int near_expiry_max = 2;
const int min_usable_vials = 1;

// module 5 constants
const int readings_per_day = 12;
const int hours_per_slot = 2;
const double sensor_fail_val = -99.0;
const int max_failed_readings = 4;
const double safe_temp_min = 2.0;
const double safe_temp_max = 8.0;
const double critical_temp_max = 12.0;
const int max_consecutive_unsafe = 3;
const double round_eps = 1e-9;

// module 7 constants
const int num_bhus = 5;
const int max_request_lines = 50;
const int pop_divisor = 1000;
const int days_weight = 2;

// module 8 constants
const int max_batches = 100;
const int reserve_percent = 10;
const int percent_base = 100;
const int min_partial_divisor = 5;

// module 9 constants
const int num_box_sizes = 3;
const int box_large_cap = 50;
const int box_medium_cap = 30;
const int box_small_cap = 5;
const int opv_vaccine_idx = 1;

// module 10 constants
const int num_locations = 6;
const int max_van_vials = 90;
const double van_speed_kmph = 50.0;
const double hours_per_stop = 0.25;
const double max_trip_hours = 8.0;
const int max_trips = 5;

// module 11 constants
const int max_undo = 5;
const int max_log_view = 15;
const int serial_digits = 4;

// module 12 constants
const double fill_rate_scale = 100.0;

// module 1 prototypes
int getnumber(string message);
bool readingfile(string usernames[], string passwords[], char roles[], int attempts[], int &user_count);
string encodingpassword(string password);
bool saveusers(string usernames[], string passwords[], char roles[], int attempts[], int user_count);
bool login(string usernames[], string passwords[], char roles[], int attempts[], int user_count, int &session_attempts, char &logged_role, string &logged_user, int &audit_serial);
bool checkpassword(string password, string username);
bool changepassword(string usernames[], string passwords[], char roles[], int attempts[], int user_count, int user_index, int &audit_serial);
int showmenu(char logged_role);
bool adduser(string usernames[], string passwords[], char roles[], int attempts[], int &user_count, int &audit_serial, string logged_user);
void unlockuser(string usernames[], string passwords[], char roles[], int attempts[], int user_count, int &audit_serial, string logged_user);
void listusers(string usernames[], char roles[], int attempts[], int user_count);
int getmonth();
void resetmonthplan(int *alloc_reserve, int alloc_given[][num_vaccines], int *batch_given, bool &alloc_done, bool &dispatch_done, int &total_km_driven);
void runsessionmenu(char logged_role, string logged_user, int current_month, string usernames[], string passwords[], char roles[], int attempts[], int &user_count, string *&codes, int *&vials, int *&recv_days, int &batch_count, double temps[][readings_per_day], bool repaired[][readings_per_day], int *failed_counts, string *fridge_statuses, bool &temps_loaded, string *bhu_names, int *bhu_pops, int *bhu_days, int *bhu_scores, int *serving_order, int demand_doses[][num_vaccines], int demand_vials[][num_vaccines], bool &bhus_loaded, int *alloc_reserve, int alloc_given[][num_vaccines], string alloc_status[][num_vaccines], string alloc_batches[][num_vaccines], int *batch_given, bool &alloc_done, int &total_km_driven, bool &dispatch_done, string *undo_types, string *undo_codes, int *undo_vials, int *undo_days, int *undo_pos, int &undo_count, int &audit_serial);

// module 2 prototypes
string batchdecoder(string &code, string *supplier, int *vaccine_num, int *expiry_yymm, int *fridge_num, char *check_letter);
void decodebatchmenu();

// module 3 prototypes
void freeinventory(string *&codes, int *&vials, int *&recv_days, int &batch_count);
void mergeoraddbatch(string *codes, int *vials, int *recv_days, int &batch_count, string code, int vial_in, int day_in);
bool loadinventory(string *&codes, int *&vials, int *&recv_days, int &batch_count);
bool saveinventory(string *codes, int *vials, int *recv_days, int batch_count);
void showinventory(string *codes, int *vials, int *recv_days, int batch_count);
bool addbatch(string *&codes, int *&vials, int *&recv_days, int &batch_count, string *undo_types, string *undo_codes, int *undo_vials, int *undo_days, int *undo_pos, int &undo_count, int &audit_serial, string logged_user);
bool editbatch(string *codes, int *vials, int *recv_days, int batch_count, string *undo_types, string *undo_codes, int *undo_vials, int *undo_days, int *undo_pos, int &undo_count, int &audit_serial, string logged_user);
bool deletebatch(string *codes, int *vials, int *recv_days, int &batch_count, string *undo_types, string *undo_codes, int *undo_vials, int *undo_days, int *undo_pos, int &undo_count, int &audit_serial, string logged_user);
void inventorymenu(string *&codes, int *&vials, int *&recv_days, int &batch_count, string *undo_types, string *undo_codes, int *undo_vials, int *undo_days, int *undo_pos, int &undo_count, int &audit_serial, string logged_user);

// module 4 prototypes
string trimupper(string text);
bool containstext(string text, string query);
bool matchpattern(string code, string pattern, int code_index, int pattern_index);
void displaymatches(string *codes, int *vials, int *recv_days, int *match_indexes, int match_count);
void searchbycode(string *codes, int *vials, int *recv_days, int batch_count);
void searchbypattern(string *codes, int *vials, int *recv_days, int batch_count);
void searchbyvaccine(string *codes, int *vials, int *recv_days, int batch_count);
void searchbystatus(string *codes, int *vials, int *recv_days, int batch_count, int current_month, string *fridge_statuses, bool temps_loaded);
void searchmenu(string *&codes, int *&vials, int *&recv_days, int &batch_count, int current_month, double temps[][readings_per_day], bool repaired[][readings_per_day], int *failed_counts, string *fridge_statuses, bool &temps_loaded);

// module 5 prototypes
string classifyfridge(double *row_temps, int failed_count);
bool loadandrepairtemps(double temps[][readings_per_day], bool repaired[][readings_per_day], int *failed_counts, string *fridge_statuses, bool &temps_loaded);
string getfridgestatus(int fridge_num, string *fridge_statuses);
void showfridgereport(double temps[][readings_per_day], bool repaired[][readings_per_day], int *failed_counts, string *fridge_statuses);

// module 6 prototypes
int getmonthsleft(int expiry_yymm, int current_month);
string getexpiryclass(int months_left);
bool checkbatchhealth(string code, int vial_count, int current_month, string *fridge_statuses, int *months_left_out, string *expiry_class_out, string *fridge_status_out, string *reason_out);
void computehealthsummary(string *codes, int *vials, int batch_count, int current_month, string *fridge_statuses, int *usable_vials, int *quarantined_vials);
void showstockhealth(string *&codes, int *&vials, int *&recv_days, int &batch_count, int current_month, double temps[][readings_per_day], bool repaired[][readings_per_day], int *failed_counts, string *fridge_statuses, bool &temps_loaded);

// module 7 prototypes
bool loadbhus(string *bhu_names, int *bhu_pops, int *bhu_days, int *bhu_scores, int *serving_order);
bool loadrequests(int demand_doses[][num_vaccines], int demand_vials[][num_vaccines]);
bool loadbhuanddemand(string *bhu_names, int *bhu_pops, int *bhu_days, int *bhu_scores, int *serving_order, int demand_doses[][num_vaccines], int demand_vials[][num_vaccines], bool &bhus_loaded);
void printdemandtable(string title, string *bhu_names, int *serving_order, int table[][num_vaccines]);
void showbhudemand(string *bhu_names, int *bhu_pops, int *bhu_days, int *bhu_scores, int *serving_order, int demand_doses[][num_vaccines], int demand_vials[][num_vaccines], bool &bhus_loaded);

// module 8 prototypes
string inttostring(int num);
bool showexistingallocation(string filename, int current_month);
int collectvaccinebatches(string *codes, int *vials, int *recv_days, int batch_count, int current_month, string *fridge_statuses, int target_vaccine, int *cand_idx);
string decideallocation(int needed, int avail, int *to_give);
string takefrombatches(string *codes, int *batch_rem, int *batch_given, int *cand_idx, int cand_count, int to_give);
void printallocplan(ostream &out, int current_month, int *alloc_reserve, string *bhu_names, int *serving_order, int demand_doses[][num_vaccines], int demand_vials[][num_vaccines], int alloc_given[][num_vaccines], string alloc_status[][num_vaccines], string alloc_batches[][num_vaccines]);
void runallocation(string *&codes, int *&vials, int *&recv_days, int &batch_count, int current_month, double temps[][readings_per_day], bool repaired[][readings_per_day], int *failed_counts, string *fridge_statuses, bool &temps_loaded, string *bhu_names, int *bhu_pops, int *bhu_days, int *bhu_scores, int *serving_order, int demand_doses[][num_vaccines], int demand_vials[][num_vaccines], bool &bhus_loaded, int *alloc_reserve, int alloc_given[][num_vaccines], string alloc_status[][num_vaccines], string alloc_batches[][num_vaccines], int *batch_given, bool &alloc_done, int &audit_serial, string logged_user);

// module 9 prototypes
void searchboxes(int size_idx, int remaining, int cur_boxes, int *box_caps, int *cur_counts, int *best_counts, int *min_boxes, int *min_empty);
void findbestboxes(int total_vials, int *best_counts, int *total_boxes_out, int *empty_places_out);
string formatboxplan(int *box_counts);
void printbhuboxes(ostream &out, string *bhu_names, int *serving_order, int alloc_given[][num_vaccines]);
void runboxcalculator();
void packingmenu(string *bhu_names, int *serving_order, int alloc_given[][num_vaccines], bool alloc_done);

// module 10 prototypes
bool loaddistances(int distances[][num_locations]);
bool betterrouteorder(int *cur_route, int *best_route, int stop_count, int *prio_rank);
void searchroute(int step, int stop_count, int *stops, bool *used, int *cur_route, int cur_km, int distances[][num_locations], int *prio_rank, int *best_route, int *best_km);
double findbestroute(int *stops, int stop_count, int distances[][num_locations], int *prio_rank, int *best_route, int *best_km_out);
void plantrips(int *serving_order, int alloc_given[][num_vaccines], int distances[][num_locations], int trip_stops[][num_bhus], int *trip_stop_counts, int *trip_vials, int *trip_km, double *trip_hours, bool *trip_special, int *trip_count_out, int *total_km_out);
void printtrips(ostream &out, int current_month, string *bhu_names, int trip_stops[][num_bhus], int *trip_stop_counts, int *trip_vials, int *trip_km, double *trip_hours, bool *trip_special, int trip_count, int total_km);
void confirmdispatch(string *codes, int *vials, int *recv_days, int batch_count, int current_month, string *bhu_names, int *serving_order, int alloc_given[][num_vaccines], int *batch_given, int trip_stops[][num_bhus], int *trip_stop_counts, int *trip_vials, int *trip_km, double *trip_hours, bool *trip_special, int trip_count, int total_km, bool &dispatch_done, int &audit_serial, string logged_user);
void rundispatch(string *codes, int *vials, int *recv_days, int batch_count, int current_month, string *bhu_names, int *serving_order, int alloc_given[][num_vaccines], int *batch_given, bool alloc_done, int &total_km_driven, bool &dispatch_done, int &audit_serial, string logged_user);

// module 11 prototypes
string formatserial(int serial_num);
int loadlastserial();
void logaction(int &audit_serial, string username, string action, string details);
void pushundo(string *undo_types, string *undo_codes, int *undo_vials, int *undo_days, int *undo_pos, int &undo_count, string type, string code, int old_vials, int old_day, int old_pos);
void insertbatchat(string *&codes, int *&vials, int *&recv_days, int &batch_count, string code, int old_vials, int old_day, int old_pos);
void undostockchange(string *&codes, int *&vials, int *&recv_days, int &batch_count, string *undo_types, string *undo_codes, int *undo_vials, int *undo_days, int *undo_pos, int &undo_count, int &audit_serial, string logged_user);
void viewauditlog();

// module 12 prototypes
void fillbhustats(int demand_vials[][num_vaccines], int alloc_given[][num_vaccines], int *bhu_ids, int **bhu_ptrs, int *bhu_needed, int *bhu_given, double *fill_rates);
void rankbhus(int **bhu_ptrs, double *fill_rates, int *bhu_scores);
void rankbatches(int **batch_ptrs, int *batch_doses, int batch_count);
void printreportparts123(ostream &out, int current_month, int *usable_vials, int *reserved_vials, int *quarantined_vials, string *fridge_statuses, string *bhu_names, int *bhu_scores, int *bhu_needed, int *bhu_given, double *fill_rates, int **bhu_ptrs);
void printreportparts45(ostream &out, int total_km_driven, string *codes, int *vials, int *batch_doses, int **batch_ptrs, int batch_count);
void generatereport(string *&codes, int *&vials, int *&recv_days, int &batch_count, int current_month, double temps[][readings_per_day], bool repaired[][readings_per_day], int *failed_counts, string *fridge_statuses, bool &temps_loaded, string *bhu_names, int *bhu_pops, int *bhu_days, int *bhu_scores, int *serving_order, int demand_doses[][num_vaccines], int demand_vials[][num_vaccines], bool &bhus_loaded, int *alloc_reserve, int alloc_given[][num_vaccines], bool alloc_done, int total_km_driven, int &audit_serial, string logged_user);

// starts the program by loading users, running the login and menu loop, and freeing memory
// parameters: none | returns: 0 on exit
int main()
{
    string usernames[max_users], passwords[max_users], logged_user;
    char roles[max_users], logged_role;
    int attempts[max_users], user_count = 0, session_attempts = 0;
    string *codes = NULL;
    int *vials = NULL, *recv_days = NULL, batch_count = 0;
    double temps[num_fridges][readings_per_day];
    bool repaired[num_fridges][readings_per_day];
    int failed_counts[num_fridges];
    string fridge_statuses[num_fridges];
    bool temps_loaded = false;
    string bhu_names[num_bhus];
    int bhu_pops[num_bhus], bhu_days[num_bhus], bhu_scores[num_bhus], serving_order[num_bhus];
    int demand_doses[num_bhus][num_vaccines], demand_vials[num_bhus][num_vaccines];
    bool bhus_loaded = false;
    int alloc_reserve[num_vaccines], alloc_given[num_bhus][num_vaccines], batch_given[max_batches];
    string alloc_status[num_bhus][num_vaccines], alloc_batches[num_bhus][num_vaccines];
    bool alloc_done = false, dispatch_done = false;
    int total_km_driven = 0, last_month = 0;
    string undo_types[max_undo], undo_codes[max_undo];
    int undo_vials[max_undo], undo_days[max_undo], undo_pos[max_undo], undo_count = 0;
    int audit_serial = loadlastserial();

    resetmonthplan(alloc_reserve, alloc_given, batch_given, alloc_done, dispatch_done, total_km_driven);
    if (!readingfile(usernames, passwords, roles, attempts, user_count))
        return 0;

    while (login(usernames, passwords, roles, attempts, user_count, session_attempts, logged_role, logged_user, audit_serial))
    {
        int current_month = getmonth();
        if (last_month != 0 && current_month != last_month)
            resetmonthplan(alloc_reserve, alloc_given, batch_given, alloc_done, dispatch_done, total_km_driven);
        last_month = current_month;
        runsessionmenu(logged_role, logged_user, current_month, usernames, passwords, roles, attempts, user_count, codes, vials, recv_days, batch_count, temps, repaired, failed_counts, fridge_statuses, temps_loaded, bhu_names, bhu_pops, bhu_days, bhu_scores, serving_order, demand_doses, demand_vials, bhus_loaded, alloc_reserve, alloc_given, alloc_status, alloc_batches, batch_given, alloc_done, total_km_driven, dispatch_done, undo_types, undo_codes, undo_vials, undo_days, undo_pos, undo_count, audit_serial);
        cout << "Logged out successfully." << endl;
    }

    freeinventory(codes, vials, recv_days, batch_count);
    return 0;
}

// module 1 functions

// safely reads a non-negative integer without crashing on letters or empty lines
// parameters: prompt message | returns: valid integer entered by user
int getnumber(string message)
{
    string input;
    while (true)
    {
        cout << message;
        getline(cin, input);
        bool valid = (!input.empty() && (int)input.length() <= max_input_digits);
        int number = 0;
        for (int i = 0; i < (int)input.length() && valid; i++)
        {
            if (!isdigit(input[i]))
                valid = false;
            else
                number = number * 10 + (input[i] - '0');
        }
        if (valid)
            return number;
        cout << "Invalid input. Enter a valid number." << endl;
    }
}

// reads all user records from users.txt into parallel arrays
// parameters: user arrays and user_count by reference | returns: true if file opened
bool readingfile(string usernames[], string passwords[], char roles[], int attempts[], int &user_count)
{
    ifstream user_file("users.txt");
    if (!user_file)
    {
        cout << "Error: users.txt not found!" << endl;
        return false;
    }
    user_count = 0;
    while (user_count < max_users &&
           user_file >> usernames[user_count] >> passwords[user_count] >> roles[user_count] >> attempts[user_count])
    {
        user_count++;
    }
    user_file.close();
    return true;
}

// encodes a password by shifting letters and digits forward with wrap-around
// parameters: plain password string | returns: encoded password string
string encodingpassword(string password)
{
    string encoded = "";
    for (int i = 0; i < (int)password.length(); i++)
    {
        char letter = password[i];
        if (islower(letter))
            letter = 'a' + (letter - 'a' + caesar_shift) % alphabet_size;
        else if (isupper(letter))
            letter = 'A' + (letter - 'A' + caesar_shift) % alphabet_size;
        else if (isdigit(letter))
            letter = '0' + (letter - '0' + caesar_shift) % digit_count;
        encoded = encoded + letter;
    }
    return encoded;
}

// writes all user records back to users.txt
// parameters: user arrays and user_count | returns: true if file saved
bool saveusers(string usernames[], string passwords[], char roles[], int attempts[], int user_count)
{
    ofstream user_file("users.txt");
    if (!user_file)
    {
        cout << "Error saving users.txt!" << endl;
        return false;
    }
    for (int i = 0; i < user_count; i++)
        user_file << usernames[i] << " " << passwords[i] << " " << roles[i] << " " << attempts[i] << endl;
    user_file.close();
    return true;
}

// handles user login, lock checks, failed attempts, and forced password change
// parameters: user arrays, user_count, session_attempts, role, username, audit_serial | returns: true on login
bool login(string usernames[], string passwords[], char roles[], int attempts[], int user_count, int &session_attempts, char &logged_role, string &logged_user, int &audit_serial)
{
    string entered_user, entered_pass;
    while (session_attempts < max_session_attempts)
    {
        cout << "Enter username: ";
        getline(cin, entered_user);
        cout << "Enter password: ";
        getline(cin, entered_pass);
        int user_index = -1;
        for (int i = 0; i < user_count; i++)
            if (usernames[i] == entered_user)
                user_index = i;
        if (user_index == -1 || attempts[user_index] >= max_lock_attempts)
        {
            session_attempts++;
            string who = (user_index == -1) ? (entered_user.empty() ? "UNKNOWN" : entered_user) : usernames[user_index];
            string msg = (user_index == -1) ? "User does not exist" : "Account is locked";
            logaction(audit_serial, who, "LOGIN-FAIL", msg);
            cout << msg << "! (Session failed tries: " << session_attempts << "/" << max_session_attempts << ")" << endl;
        }
        else if (encodingpassword(entered_pass) == passwords[user_index])
        {
            attempts[user_index] = 0;
            if (!saveusers(usernames, passwords, roles, attempts, user_count))
                return false;
            if (!checkpassword(entered_pass, usernames[user_index]))
            {
                cout << "Your old password breaks the policy. You must set a new password." << endl;
                if (!changepassword(usernames, passwords, roles, attempts, user_count, user_index, audit_serial))
                    return false;
            }
            logged_role = roles[user_index];
            logged_user = usernames[user_index];
            logaction(audit_serial, logged_user, "LOGIN", "Login successful");
            cout << "Login successful! Welcome, " << logged_user << endl;
            return true;
        }
        else
        {
            attempts[user_index]++;
            session_attempts++;
            if (!saveusers(usernames, passwords, roles, attempts, user_count))
                return false;
            logaction(audit_serial, usernames[user_index], "LOGIN-FAIL", "Incorrect password");
            if (attempts[user_index] >= max_lock_attempts)
            {
                logaction(audit_serial, usernames[user_index], "LOCKED", "Account locked after failed attempts");
                cout << "Account is now locked! (Session failed tries: " << session_attempts << "/" << max_session_attempts << ")" << endl;
            }
            else
                cout << "Incorrect password! Attempts left: " << max_lock_attempts - attempts[user_index]
                     << " (Session failed tries: " << session_attempts << "/" << max_session_attempts << ")" << endl;
        }
    }
    cout << "Too many failed attempts (" << max_session_attempts << "/" << max_session_attempts << "). Program closing!" << endl;
    return false;
}

// checks if a password meets length, character, space, and username rules
// parameters: password string and username string | returns: true if valid
bool checkpassword(string password, string username)
{
    int pass_len = (int)password.length(), user_len = (int)username.length();
    if (pass_len < min_pass_len || pass_len > max_pass_len)
    {
        cout << "Password must be " << min_pass_len << " to " << max_pass_len << " characters." << endl;
        return false;
    }
    int upper_count = 0, lower_count = 0, digit_total = 0, special_count = 0;
    for (int i = 0; i < pass_len; i++)
    {
        if (isspace(password[i]))
        {
            cout << "Password must not contain spaces." << endl;
            return false;
        }
        else if (isupper(password[i]))
            upper_count++;
        else if (islower(password[i]))
            lower_count++;
        else if (isdigit(password[i]))
            digit_total++;
        else if (password[i] == '@' || password[i] == '#' || password[i] == '$' || password[i] == '%')
            special_count++;
    }
    if (upper_count == 0 || lower_count == 0 || digit_total == 0 || special_count == 0)
    {
        cout << "Password needs an uppercase, lowercase, digit, and one of @ # $ %." << endl;
        return false;
    }
    for (int i = 0; i <= pass_len - user_len && user_len > 0; i++)
    {
        bool match = true;
        for (int j = 0; j < user_len && match; j++)
            if (tolower(password[i + j]) != tolower(username[j]))
                match = false;
        if (match)
        {
            cout << "Password must not contain the username." << endl;
            return false;
        }
    }
    return true;
}

// forces a user to enter and save a new valid password
// parameters: user arrays, user_count, and user_index | returns: true if saved
bool changepassword(string usernames[], string passwords[], char roles[], int attempts[], int user_count, int user_index, int &audit_serial)
{
    string new_password;
    do
    {
        cout << "Enter new password: ";
        getline(cin, new_password);
    } while (!checkpassword(new_password, usernames[user_index]));

    passwords[user_index] = encodingpassword(new_password);
    if (!saveusers(usernames, passwords, roles, attempts, user_count))
        return false;
    logaction(audit_serial, usernames[user_index], "PASSWORD-CHANGE", "Password updated to meet policy");
    cout << "Password changed successfully!" << endl;
    return true;
}

// displays menu options allowed for the logged-in role and gets a valid choice
// parameters: logged_role character | returns: selected menu choice
int showmenu(char logged_role)
{
    int max_choice = 3;
    cout << endl << "1. Search" << endl << "2. Generate Reports" << endl;
    if (logged_role == 'V')
    {
        cout << "3. Logout" << endl;
    }
    else if (logged_role == 'S')
    {
        cout << "3. Decode Batch Code" << endl << "4. Inventory Management" << endl;
        cout << "5. Cold Room Temperature Monitor" << endl << "6. Expiry and Stock Health" << endl;
        cout << "7. BHU Registry and Demand Table" << endl << "8. Allocation Engine" << endl;
        cout << "9. Cold Box Packing" << endl << "10. Trip and Route Planner" << endl;
        cout << "11. Logout" << endl;
        max_choice = 11;
    }
    else if (logged_role == 'A')
    {
        cout << "3. Decode Batch Code" << endl << "4. Inventory Management" << endl;
        cout << "5. Cold Room Temperature Monitor" << endl << "6. Expiry and Stock Health" << endl;
        cout << "7. BHU Registry and Demand Table" << endl << "8. Allocation Engine" << endl;
        cout << "9. Cold Box Packing" << endl << "10. Trip and Route Planner" << endl;
        cout << "11. Add User" << endl << "12. Unlock User" << endl << "13. List Users" << endl;
        cout << "14. View Audit Log (Last 15)" << endl << "15. Logout" << endl;
        max_choice = 15;
    }
    int choice = getnumber("Enter your choice: ");
    while (choice < 1 || choice > max_choice)
    {
        cout << "Invalid choice! Please try again." << endl;
        choice = getnumber("Enter your choice: ");
    }
    return choice;
}

// lets an admin add a new unique user with a valid password and role
// parameters: user arrays and user_count by reference | returns: true if added
bool adduser(string usernames[], string passwords[], char roles[], int attempts[], int &user_count, int &audit_serial, string logged_user)
{
    if (user_count >= max_users)
    {
        cout << "User limit reached!" << endl;
        return false;
    }
    string new_user, new_pass, role_input;
    while (true)
    {
        cout << "Enter new username: ";
        getline(cin, new_user);
        int name_len = (int)new_user.length();
        bool has_space = false, exists = false;
        for (int i = 0; i < name_len; i++)
            if (isspace(new_user[i]))
                has_space = true;
        for (int i = 0; i < user_count && !exists; i++)
        {
            bool same = ((int)usernames[i].length() == name_len);
            for (int j = 0; j < name_len && same; j++)
                if (tolower(usernames[i][j]) != tolower(new_user[j]))
                    same = false;
            if (same)
                exists = true;
        }
        if (name_len < min_user_len || name_len > max_user_len || has_space)
            cout << "Username must be " << min_user_len << " to " << max_user_len << " characters without spaces!" << endl;
        else if (exists)
            cout << "Username already exists!" << endl;
        else
            break;
    }
    do
    {
        cout << "Enter password: ";
        getline(cin, new_pass);
    } while (!checkpassword(new_pass, new_user));
    while (true)
    {
        cout << "Enter role (A/S/V): ";
        getline(cin, role_input);
        if (role_input.length() == 1 && (toupper(role_input[0]) == 'A' || toupper(role_input[0]) == 'S' || toupper(role_input[0]) == 'V'))
            break;
        cout << "Invalid role! Enter A, S, or V." << endl;
    }
    usernames[user_count] = new_user;
    passwords[user_count] = encodingpassword(new_pass);
    roles[user_count] = toupper(role_input[0]);
    attempts[user_count] = 0;
    user_count++;
    if (!saveusers(usernames, passwords, roles, attempts, user_count))
        return false;
    string role_text(1, roles[user_count - 1]);
    logaction(audit_serial, logged_user, "USER-ADD", "Added user " + new_user + " role " + role_text);
    cout << "User added successfully!" << endl;
    return true;
}

// resets a user's failed attempts to zero and saves users.txt
// parameters: user arrays and user_count | returns: void
void unlockuser(string usernames[], string passwords[], char roles[], int attempts[], int user_count, int &audit_serial, string logged_user)
{
    string target_user;
    cout << "Enter username to unlock: ";
    getline(cin, target_user);
    for (int i = 0; i < user_count; i++)
    {
        if (usernames[i] == target_user)
        {
            attempts[i] = 0;
            if (saveusers(usernames, passwords, roles, attempts, user_count))
            {
                logaction(audit_serial, logged_user, "UNLOCK", "Unlocked user " + target_user);
                cout << "User unlocked successfully!" << endl;
            }
            return;
        }
    }
    cout << "Username not found!" << endl;
}

// displays all users with their role and failed attempts without passwords
// parameters: usernames, roles, attempts arrays and user_count | returns: void
void listusers(string usernames[], char roles[], int attempts[], int user_count)
{
    for (int i = 0; i < user_count; i++)
        cout << "Username: " << usernames[i] << " | Role: " << roles[i] << " | Attempts: " << attempts[i] << endl;
}

// prompts for and validates the current month in YYMM format
// parameters: none | returns: valid YYMM integer
int getmonth()
{
    while (true)
    {
        int input_date = getnumber("Enter current month (YYMM): ");
        int year_part = input_date / 100;
        int month_part = input_date % 100;
        if (year_part >= min_year && year_part <= max_year && month_part >= min_month && month_part <= max_month)
            return input_date;
        cout << "Invalid month! Year must be " << min_year << "-" << max_year << " and month 01-12." << endl;
    }
}

// clears monthly allocation and dispatch plan state between months or at startup
// parameters: alloc_reserve, alloc_given, batch_given, alloc_done, dispatch_done, total_km_driven | returns: void
void resetmonthplan(int *alloc_reserve, int alloc_given[][num_vaccines], int *batch_given, bool &alloc_done, bool &dispatch_done, int &total_km_driven)
{
    alloc_done = false;
    dispatch_done = false;
    total_km_driven = 0;
    for (int v = 0; v < num_vaccines; v++)
    {
        alloc_reserve[v] = 0;
        for (int b = 0; b < num_bhus; b++)
            alloc_given[b][v] = 0;
    }
    for (int i = 0; i < max_batches; i++)
        batch_given[i] = 0;
}

// runs the logged-in user's menu loop until logout and dispatches to each module
// parameters: session info and shared module arrays by parameter | returns: void
void runsessionmenu(char logged_role, string logged_user, int current_month, string usernames[], string passwords[], char roles[], int attempts[], int &user_count, string *&codes, int *&vials, int *&recv_days, int &batch_count, double temps[][readings_per_day], bool repaired[][readings_per_day], int *failed_counts, string *fridge_statuses, bool &temps_loaded, string *bhu_names, int *bhu_pops, int *bhu_days, int *bhu_scores, int *serving_order, int demand_doses[][num_vaccines], int demand_vials[][num_vaccines], bool &bhus_loaded, int *alloc_reserve, int alloc_given[][num_vaccines], string alloc_status[][num_vaccines], string alloc_batches[][num_vaccines], int *batch_given, bool &alloc_done, int &total_km_driven, bool &dispatch_done, string *undo_types, string *undo_codes, int *undo_vials, int *undo_days, int *undo_pos, int &undo_count, int &audit_serial)
{
    while (true)
    {
        int choice = showmenu(logged_role);
        if ((logged_role == 'V' && choice == 3) || (logged_role == 'S' && choice == 11) || (logged_role == 'A' && choice == 15))
            break;
        else if (choice == 1)
            searchmenu(codes, vials, recv_days, batch_count, current_month, temps, repaired, failed_counts, fridge_statuses, temps_loaded);
        else if (choice == 2)
            generatereport(codes, vials, recv_days, batch_count, current_month, temps, repaired, failed_counts, fridge_statuses, temps_loaded, bhu_names, bhu_pops, bhu_days, bhu_scores, serving_order, demand_doses, demand_vials, bhus_loaded, alloc_reserve, alloc_given, alloc_done, total_km_driven, audit_serial, logged_user);
        else if ((logged_role == 'S' || logged_role == 'A') && choice == 3)
            decodebatchmenu();
        else if ((logged_role == 'S' || logged_role == 'A') && choice == 4)
            inventorymenu(codes, vials, recv_days, batch_count, undo_types, undo_codes, undo_vials, undo_days, undo_pos, undo_count, audit_serial, logged_user);
        else if ((logged_role == 'S' || logged_role == 'A') && choice == 5)
        {
            if (loadandrepairtemps(temps, repaired, failed_counts, fridge_statuses, temps_loaded))
                showfridgereport(temps, repaired, failed_counts, fridge_statuses);
        }
        else if ((logged_role == 'S' || logged_role == 'A') && choice == 6)
            showstockhealth(codes, vials, recv_days, batch_count, current_month, temps, repaired, failed_counts, fridge_statuses, temps_loaded);
        else if ((logged_role == 'S' || logged_role == 'A') && choice == 7)
            showbhudemand(bhu_names, bhu_pops, bhu_days, bhu_scores, serving_order, demand_doses, demand_vials, bhus_loaded);
        else if ((logged_role == 'S' || logged_role == 'A') && choice == 8)
            runallocation(codes, vials, recv_days, batch_count, current_month, temps, repaired, failed_counts, fridge_statuses, temps_loaded, bhu_names, bhu_pops, bhu_days, bhu_scores, serving_order, demand_doses, demand_vials, bhus_loaded, alloc_reserve, alloc_given, alloc_status, alloc_batches, batch_given, alloc_done, audit_serial, logged_user);
        else if ((logged_role == 'S' || logged_role == 'A') && choice == 9)
            packingmenu(bhu_names, serving_order, alloc_given, alloc_done);
        else if ((logged_role == 'S' || logged_role == 'A') && choice == 10)
            rundispatch(codes, vials, recv_days, batch_count, current_month, bhu_names, serving_order, alloc_given, batch_given, alloc_done, total_km_driven, dispatch_done, audit_serial, logged_user);
        else if (logged_role == 'A' && choice == 11)
            adduser(usernames, passwords, roles, attempts, user_count, audit_serial, logged_user);
        else if (logged_role == 'A' && choice == 12)
            unlockuser(usernames, passwords, roles, attempts, user_count, audit_serial, logged_user);
        else if (logged_role == 'A' && choice == 13)
            listusers(usernames, roles, attempts, user_count);
        else if (logged_role == 'A' && choice == 14)
            viewauditlog();
    }
}

// module 2 functions

// cleans, validates, and decodes a batch code into its five parts via pointers
// parameters: code by ref and 5 pointers for decoded parts | returns: "OK" or first error name
string batchdecoder(string &code, string *supplier, int *vaccine_num, int *expiry_yymm, int *fridge_num, char *check_letter)
{
    int start = 0, end = (int)code.length() - 1;
    while (start <= end && isspace(code[start]))
        start++;
    while (end >= start && isspace(code[end]))
        end--;
    string clean_code = "";
    for (int i = start; i <= end; i++)
        clean_code = clean_code + (char)toupper(code[i]);
    code = clean_code;

    if ((int)code.length() != code_len || code[hyphen_1] != '-' || code[hyphen_2] != '-' ||
        code[hyphen_3] != '-' || code[hyphen_4] != '-')
        return "FORMAT";

    *supplier = "";
    for (int i = 0; i < supplier_len; i++)
    {
        if (!isalpha(code[i]))
            return "SUPPLIER";
        *supplier = *supplier + code[i];
    }

    if (code[4] != 'V' || !isdigit(code[5]) || !isdigit(code[6]))
        return "VACCINE";
    int vaccine_id = (code[5] - '0') * 10 + (code[6] - '0');
    if (vaccine_id < 1 || vaccine_id > num_vaccines)
        return "VACCINE";
    *vaccine_num = vaccine_id;

    for (int i = 8; i <= 11; i++)
        if (!isdigit(code[i]))
            return "MONTH";
    int date_value = (code[8] - '0') * 1000 + (code[9] - '0') * 100 + (code[10] - '0') * 10 + (code[11] - '0');
    if (date_value % 100 < min_month || date_value % 100 > max_month)
        return "MONTH";
    *expiry_yymm = date_value;

    if (code[13] != 'F' || !isdigit(code[14]))
        return "FRIDGE";
    int fridge_id = code[14] - '0';
    if (fridge_id < 1 || fridge_id > num_fridges)
        return "FRIDGE";
    *fridge_num = fridge_id;

    int digit_sum = 0;
    for (int i = 0; i < code_len - 1; i++)
        if (isdigit(code[i]))
            digit_sum = digit_sum + (code[i] - '0');
    *check_letter = 'A' + (digit_sum % alphabet_size);

    if (code[code_len - 1] != *check_letter)
        return "CHECK";
    return "OK";
}

// asks the user for a batch code, decodes it, and displays the plain-word result
// parameters: none | returns: void
void decodebatchmenu()
{
    string code, supplier;
    int vaccine_num = 0, expiry_yymm = 0, fridge_num = 0;
    char check_letter = ' ';
    cout << "Enter batch code (e.g. QTA-V03-2702-F2-Q): ";
    getline(cin, code);

    string status = batchdecoder(code, &supplier, &vaccine_num, &expiry_yymm, &fridge_num, &check_letter);
    if (status == "OK")
    {
        cout << "Valid: Supplier " << supplier << ", " << vaccine_names[vaccine_num - 1]
             << ", expires " << month_names[(expiry_yymm % 100) - 1] << " " << 2000 + (expiry_yymm / 100)
             << ", Fridge " << fridge_num << endl;
        cout << "Saved code: " << code << endl;
    }
    else if (status == "CHECK")
        cout << "Invalid code: CHECK error (expected check letter: " << check_letter << ")" << endl;
    else
        cout << "Invalid code: " << status << " error" << endl;
}

// module 3 functions

// frees dynamic inventory arrays and resets pointers and batch_count
// parameters: inventory array pointers and batch_count by ref | returns: void
void freeinventory(string *&codes, int *&vials, int *&recv_days, int &batch_count)
{
    delete[] codes;
    delete[] vials;
    delete[] recv_days;
    codes = NULL;
    vials = NULL;
    recv_days = NULL;
    batch_count = 0;
}

// merges a duplicate batch or appends a new batch into pre-allocated inventory arrays (R3.4)
// parameters: inventory array pointers, batch_count by ref, code, vial_in, day_in | returns: void
void mergeoraddbatch(string *codes, int *vials, int *recv_days, int &batch_count, string code, int vial_in, int day_in)
{
    for (int j = 0; j < batch_count; j++)
    {
        if (codes[j] == code)
        {
            vials[j] = vials[j] + vial_in;
            if (day_in < recv_days[j])
                recv_days[j] = day_in;
            return;
        }
    }
    codes[batch_count] = code;
    vials[batch_count] = vial_in;
    recv_days[batch_count] = day_in;
    batch_count++;
}

// loads inventory.txt into dynamic arrays, merges duplicates, and logs invalid lines
// parameters: inventory array pointers and batch_count by ref | returns: true if loaded
bool loadinventory(string *&codes, int *&vials, int *&recv_days, int &batch_count)
{
    ifstream inv_file("inventory.txt");
    if (!inv_file)
    {
        cout << "Error: inventory.txt not found!" << endl;
        return false;
    }
    int total_lines = 0;
    if (!(inv_file >> total_lines) || total_lines < 0)
    {
        cout << "Error: invalid inventory.txt format!" << endl;
        inv_file.close();
        return false;
    }
    ofstream rejected_file("rejected.txt");
    if (!rejected_file)
    {
        cout << "Error: could not open rejected.txt!" << endl;
        inv_file.close();
        return false;
    }
    freeinventory(codes, vials, recv_days, batch_count);
    if (total_lines > 0)
    {
        codes = new string[total_lines];
        vials = new int[total_lines];
        recv_days = new int[total_lines];
    }
    int rejected_count = 0, vial_in = 0, day_in = 0, vaccine_num = 0, expiry_yymm = 0, fridge_num = 0;
    string code, supplier;
    char check_letter = ' ';
    for (int i = 0; i < total_lines; i++)
    {
        if (!(inv_file >> code >> vial_in >> day_in))
        {
            cout << "Warning: inventory.txt ended early (missing records)." << endl;
            break;
        }
        string status = batchdecoder(code, &supplier, &vaccine_num, &expiry_yymm, &fridge_num, &check_letter);
        if (status != "OK" || vial_in < 0 || day_in < min_day || day_in > max_day)
        {
            rejected_file << code << " " << vial_in << " " << day_in << " | " << (status != "OK" ? status : "DATA") << endl;
            rejected_count++;
        }
        else
            mergeoraddbatch(codes, vials, recv_days, batch_count, code, vial_in, day_in);
    }
    inv_file.close();
    rejected_file.close();
    cout << "Loaded " << batch_count << " batches. Rejected " << rejected_count << " lines (saved to rejected.txt)." << endl;
    return true;
}

// rewrites inventory.txt with the current batch_count and all batches
// parameters: inventory array pointers and batch_count | returns: true if saved
bool saveinventory(string *codes, int *vials, int *recv_days, int batch_count)
{
    ofstream inv_file("inventory.txt");
    if (!inv_file)
    {
        cout << "Error saving inventory.txt!" << endl;
        return false;
    }
    inv_file << batch_count << endl;
    for (int i = 0; i < batch_count; i++)
        inv_file << codes[i] << " " << vials[i] << " " << recv_days[i] << endl;
    inv_file.close();
    return true;
}

// displays all batches in an aligned table with vaccine name, vials, doses, day, and fridge
// parameters: inventory array pointers and batch_count | returns: void
void showinventory(string *codes, int *vials, int *recv_days, int batch_count)
{
    if (batch_count == 0)
    {
        cout << "No inventory loaded or stock is empty." << endl;
        return;
    }
    cout << endl << left << setw(20) << "Code" << setw(22) << "Vaccine" << setw(10) << "Vials"
         << setw(10) << "Doses" << setw(10) << "Recv Day" << setw(8) << "Fridge" << endl;
    cout << string(80, '-') << endl;

    string supplier;
    int vaccine_num = 0, expiry_yymm = 0, fridge_num = 0;
    char check_letter = ' ';
    for (int i = 0; i < batch_count; i++)
    {
        string temp_code = codes[i];
        batchdecoder(temp_code, &supplier, &vaccine_num, &expiry_yymm, &fridge_num, &check_letter);
        int total_doses = vials[i] * doses_per_vial[vaccine_num - 1];
        cout << left << setw(20) << codes[i] << setw(22) << vaccine_names[vaccine_num - 1];
        if (vials[i] == 0)
            cout << setw(10) << "EMPTY";
        else
            cout << setw(10) << vials[i];
        cout << setw(10) << total_doses << setw(10) << recv_days[i] << setw(8) << fridge_num << endl;
    }
}

// adds a new batch (growing dynamic arrays by 1) or merges if duplicate, then saves
// parameters: inventory array pointers and batch_count by ref | returns: true if added
bool addbatch(string *&codes, int *&vials, int *&recv_days, int &batch_count, string *undo_types, string *undo_codes, int *undo_vials, int *undo_days, int *undo_pos, int &undo_count, int &audit_serial, string logged_user)
{
    if (codes == NULL && batch_count == 0)
    {
        ifstream check_inv("inventory.txt");
        if (check_inv)
        {
            check_inv.close();
            loadinventory(codes, vials, recv_days, batch_count);
        }
    }
    string code, supplier;
    int vaccine_num = 0, expiry_yymm = 0, fridge_num = 0;
    char check_letter = ' ';
    cout << "Enter batch code: ";
    getline(cin, code);
    string status = batchdecoder(code, &supplier, &vaccine_num, &expiry_yymm, &fridge_num, &check_letter);
    if (status != "OK")
    {
        cout << "Invalid batch code: " << status << " error";
        if (status == "CHECK")
            cout << " (expected: " << check_letter << ")";
        cout << endl;
        return false;
    }
    int vial_in = getnumber("Enter number of vials: ");
    int day_in = getnumber("Enter received day (1-31): ");
    while (day_in < min_day || day_in > max_day)
        day_in = getnumber("Invalid day! Enter received day (1-31): ");

    for (int i = 0; i < batch_count; i++)
    {
        if (codes[i] == code)
        {
            int old_vials = vials[i], old_day = recv_days[i];
            vials[i] = vials[i] + vial_in;
            if (day_in < recv_days[i])
                recv_days[i] = day_in;
            if (!saveinventory(codes, vials, recv_days, batch_count))
                return false;
            pushundo(undo_types, undo_codes, undo_vials, undo_days, undo_pos, undo_count, "MERGE", code, old_vials, old_day, i);
            logaction(audit_serial, logged_user, "ADD", code + " merged +" + inttostring(vial_in) + " vials");
            cout << "Batch already existed; vials merged and saved." << endl;
            return true;
        }
    }
    insertbatchat(codes, vials, recv_days, batch_count, code, vial_in, day_in, batch_count);
    if (!saveinventory(codes, vials, recv_days, batch_count))
        return false;
    pushundo(undo_types, undo_codes, undo_vials, undo_days, undo_pos, undo_count, "ADD", code, vial_in, day_in, batch_count - 1);
    logaction(audit_serial, logged_user, "ADD", code + " " + inttostring(vial_in) + " vials");
    cout << "Batch added and saved successfully!" << endl;
    return true;
}

// edits the vial count of an existing batch and saves inventory.txt
// parameters: inventory array pointers and batch_count | returns: true if edited
bool editbatch(string *codes, int *vials, int *recv_days, int batch_count, string *undo_types, string *undo_codes, int *undo_vials, int *undo_days, int *undo_pos, int &undo_count, int &audit_serial, string logged_user)
{
    if (batch_count == 0)
    {
        cout << "No batches loaded." << endl;
        return false;
    }
    string code, supplier;
    int vaccine_num = 0, expiry_yymm = 0, fridge_num = 0;
    char check_letter = ' ';
    cout << "Enter batch code to edit: ";
    getline(cin, code);
    string status = batchdecoder(code, &supplier, &vaccine_num, &expiry_yymm, &fridge_num, &check_letter);
    if (status != "OK")
    {
        cout << "Invalid batch code: " << status << " error" << endl;
        return false;
    }
    for (int i = 0; i < batch_count; i++)
    {
        if (codes[i] == code)
        {
            int old_vials = vials[i];
            vials[i] = getnumber("Enter new vial count: ");
            if (!saveinventory(codes, vials, recv_days, batch_count))
                return false;
            pushundo(undo_types, undo_codes, undo_vials, undo_days, undo_pos, undo_count, "EDIT", code, old_vials, recv_days[i], i);
            logaction(audit_serial, logged_user, "EDIT", code + " " + inttostring(old_vials) + " to " + inttostring(vials[i]));
            cout << "Batch updated and saved successfully!" << endl;
            return true;
        }
    }
    cout << "Batch code not found!" << endl;
    return false;
}

// deletes an existing batch from memory and saves inventory.txt
// parameters: inventory array pointers and batch_count by ref | returns: true if deleted
bool deletebatch(string *codes, int *vials, int *recv_days, int &batch_count, string *undo_types, string *undo_codes, int *undo_vials, int *undo_days, int *undo_pos, int &undo_count, int &audit_serial, string logged_user)
{
    if (batch_count == 0)
    {
        cout << "No batches loaded." << endl;
        return false;
    }
    string code, supplier;
    int vaccine_num = 0, expiry_yymm = 0, fridge_num = 0;
    char check_letter = ' ';
    cout << "Enter batch code to delete: ";
    getline(cin, code);
    string status = batchdecoder(code, &supplier, &vaccine_num, &expiry_yymm, &fridge_num, &check_letter);
    if (status != "OK")
    {
        cout << "Invalid batch code: " << status << " error" << endl;
        return false;
    }
    for (int i = 0; i < batch_count; i++)
    {
        if (codes[i] == code)
        {
            int old_vials = vials[i], old_day = recv_days[i];
            for (int j = i; j < batch_count - 1; j++)
            {
                codes[j] = codes[j + 1];
                vials[j] = vials[j + 1];
                recv_days[j] = recv_days[j + 1];
            }
            batch_count--;
            if (!saveinventory(codes, vials, recv_days, batch_count))
                return false;
            pushundo(undo_types, undo_codes, undo_vials, undo_days, undo_pos, undo_count, "DELETE", code, old_vials, old_day, i);
            logaction(audit_serial, logged_user, "DELETE", code + " (" + inttostring(old_vials) + " vials)");
            cout << "Batch deleted and saved successfully!" << endl;
            return true;
        }
    }
    cout << "Batch code not found!" << endl;
    return false;
}

// displays the inventory sub-menu for loading, viewing, adding, editing, and deleting stock
// parameters: inventory array pointers and batch_count by ref | returns: void
void inventorymenu(string *&codes, int *&vials, int *&recv_days, int &batch_count, string *undo_types, string *undo_codes, int *undo_vials, int *undo_days, int *undo_pos, int &undo_count, int &audit_serial, string logged_user)
{
    while (true)
    {
        cout << endl << "--- Inventory Management ---" << endl;
        cout << "1. Load Inventory from File" << endl << "2. Show Stock Table" << endl;
        cout << "3. Add Batch" << endl << "4. Edit Batch Vials" << endl;
        cout << "5. Delete Batch" << endl << "6. Undo Last Stock Change" << endl;
        cout << "7. Back to Main Menu" << endl;
        int choice = getnumber("Enter your choice: ");
        if (choice == 1)
        {
            if (loadinventory(codes, vials, recv_days, batch_count))
                undo_count = 0;
        }
        else if (choice == 2)
            showinventory(codes, vials, recv_days, batch_count);
        else if (choice == 3)
            addbatch(codes, vials, recv_days, batch_count, undo_types, undo_codes, undo_vials, undo_days, undo_pos, undo_count, audit_serial, logged_user);
        else if (choice == 4)
            editbatch(codes, vials, recv_days, batch_count, undo_types, undo_codes, undo_vials, undo_days, undo_pos, undo_count, audit_serial, logged_user);
        else if (choice == 5)
            deletebatch(codes, vials, recv_days, batch_count, undo_types, undo_codes, undo_vials, undo_days, undo_pos, undo_count, audit_serial, logged_user);
        else if (choice == 6)
            undostockchange(codes, vials, recv_days, batch_count, undo_types, undo_codes, undo_vials, undo_days, undo_pos, undo_count, audit_serial, logged_user);
        else if (choice == 7)
            break;
        else
            cout << "Invalid choice! Please try again." << endl;
    }
}

// module 4 functions

// trims leading and trailing spaces and converts text to uppercase
// parameters: input string | returns: cleaned uppercase string
string trimupper(string text)
{
    int start = 0, end = (int)text.length() - 1;
    while (start <= end && isspace(text[start]))
        start++;
    while (end >= start && isspace(text[end]))
        end--;
    string out = "";
    for (int i = start; i <= end; i++)
        out = out + (char)toupper(text[i]);
    return out;
}

// checks if text contains query anywhere ignoring capitals using a manual loop (no find)
// parameters: text string and query string | returns: true if query is found in text
bool containstext(string text, string query)
{
    int text_len = (int)text.length();
    int query_len = (int)query.length();
    if (query_len == 0 || query_len > text_len)
        return false;
    for (int i = 0; i <= text_len - query_len; i++)
    {
        bool matched = true;
        for (int j = 0; j < query_len && matched; j++)
            if (tolower(text[i + j]) != tolower(query[j]))
                matched = false;
        if (matched)
            return true;
    }
    return false;
}

// recursively checks if a batch code matches a wildcard pattern (? and *) ignoring capitals
// parameters: code, pattern, code_index, pattern_index | returns: true if whole code matches
bool matchpattern(string code, string pattern, int code_index, int pattern_index)
{
    int code_size = (int)code.length();
    int pattern_size = (int)pattern.length();
    if (pattern_index == pattern_size)
        return (code_index == code_size);
    if (pattern[pattern_index] == '*')
    {
        if (pattern_index + 1 < pattern_size && pattern[pattern_index + 1] == '*')
            return matchpattern(code, pattern, code_index, pattern_index + 1);
        if (matchpattern(code, pattern, code_index, pattern_index + 1))
            return true;
        if (code_index < code_size && matchpattern(code, pattern, code_index + 1, pattern_index))
            return true;
        return false;
    }
    if (code_index < code_size && (pattern[pattern_index] == '?' || tolower(code[code_index]) == tolower(pattern[pattern_index])))
        return matchpattern(code, pattern, code_index + 1, pattern_index + 1);
    return false;
}

// displays matching batches using Module 3 table format followed by the match count
// parameters: inventory pointers, match_indexes pointer, match_count | returns: void
void displaymatches(string *codes, int *vials, int *recv_days, int *match_indexes, int match_count)
{
    if (match_count == 0)
    {
        cout << "No matching batches found." << endl;
        return;
    }
    string *match_codes = new string[match_count];
    int *match_vials = new int[match_count];
    int *match_days = new int[match_count];
    for (int i = 0; i < match_count; i++)
    {
        int batch_index = match_indexes[i];
        match_codes[i] = codes[batch_index];
        match_vials[i] = vials[batch_index];
        match_days[i] = recv_days[batch_index];
    }
    showinventory(match_codes, match_vials, match_days, match_count);
    cout << "Total matches found: " << match_count << endl;
    delete[] match_codes;
    delete[] match_vials;
    delete[] match_days;
}

// searches inventory for batches whose code contains the typed text anywhere
// parameters: inventory pointers and batch_count | returns: void
void searchbycode(string *codes, int *vials, int *recv_days, int batch_count)
{
    if (batch_count == 0)
        return;
    string search_text;
    cout << "Enter part of batch code: ";
    getline(cin, search_text);
    int *match_indexes = new int[batch_count];
    int match_count = 0;
    for (int i = 0; i < batch_count; i++)
    {
        if (containstext(codes[i], search_text))
        {
            match_indexes[match_count] = i;
            match_count++;
        }
    }
    displaymatches(codes, vials, recv_days, match_indexes, match_count);
    delete[] match_indexes;
}

// searches inventory for batches matching a wildcard pattern (? and *) recursively
// parameters: inventory pointers and batch_count | returns: void
void searchbypattern(string *codes, int *vials, int *recv_days, int batch_count)
{
    if (batch_count == 0)
        return;
    string pattern;
    cout << "Enter pattern (? for 1 char, * for any chars): ";
    getline(cin, pattern);
    int *match_indexes = new int[batch_count];
    int match_count = 0;
    for (int i = 0; i < batch_count; i++)
    {
        if (matchpattern(codes[i], pattern, 0, 0))
        {
            match_indexes[match_count] = i;
            match_count++;
        }
    }
    displaymatches(codes, vials, recv_days, match_indexes, match_count);
    delete[] match_indexes;
}

// searches inventory for batches matching a vaccine name ignoring capitals
// parameters: inventory pointers and batch_count | returns: void
void searchbyvaccine(string *codes, int *vials, int *recv_days, int batch_count)
{
    if (batch_count == 0)
        return;
    string vaccine_query;
    cout << "Enter vaccine name (e.g. Measles, BCG, OPV, Pentavalent, TT): ";
    getline(cin, vaccine_query);
    int start = 0, end = (int)vaccine_query.length() - 1;
    while (start <= end && isspace(vaccine_query[start]))
        start++;
    while (end >= start && isspace(vaccine_query[end]))
        end--;
    string clean_query = "";
    for (int i = start; i <= end; i++)
        clean_query = clean_query + vaccine_query[i];

    int *match_indexes = new int[batch_count];
    int match_count = 0;
    string supplier;
    int vaccine_num = 0, expiry_yymm = 0, fridge_num = 0;
    char check_letter = ' ';
    for (int i = 0; i < batch_count; i++)
    {
        string temp_code = codes[i];
        batchdecoder(temp_code, &supplier, &vaccine_num, &expiry_yymm, &fridge_num, &check_letter);
        if (containstext(vaccine_names[vaccine_num - 1], clean_query))
        {
            match_indexes[match_count] = i;
            match_count++;
        }
    }
    displaymatches(codes, vials, recv_days, match_indexes, match_count);
    delete[] match_indexes;
}

// searches inventory by batch status using Module 5 fridge statuses and Module 6 expiry rules
// parameters: inventory pointers, batch_count, current_month, fridge_statuses, temps_loaded | returns: void
void searchbystatus(string *codes, int *vials, int *recv_days, int batch_count, int current_month, string *fridge_statuses, bool temps_loaded)
{
    if (batch_count == 0)
        return;
    string status_input;
    cout << "Enter status (EXPIRED, NEAR-EXPIRY, OK, WARNING, COMPROMISED, EMPTY): ";
    getline(cin, status_input);
    string target_status = trimupper(status_input);

    if (target_status != "EXPIRED" && target_status != "NEAR-EXPIRY" && target_status != "OK" &&
        target_status != "WARNING" && target_status != "COMPROMISED" && target_status != "EMPTY")
    {
        cout << "Invalid status! Enter EXPIRED, NEAR-EXPIRY, OK, WARNING, COMPROMISED, or EMPTY." << endl;
        return;
    }
    if ((target_status == "WARNING" || target_status == "COMPROMISED") && !temps_loaded)
    {
        cout << "Error: temperature data could not be loaded from temp_log.txt." << endl;
        return;
    }

    int *match_indexes = new int[batch_count];
    int match_count = 0, vaccine_num = 0, expiry_yymm = 0, fridge_num = 0;
    string supplier;
    char check_letter = ' ';
    for (int i = 0; i < batch_count; i++)
    {
        string temp_code = codes[i];
        batchdecoder(temp_code, &supplier, &vaccine_num, &expiry_yymm, &fridge_num, &check_letter);
        string exp_class = getexpiryclass(getmonthsleft(expiry_yymm, current_month));
        string fridge_status = temps_loaded ? getfridgestatus(fridge_num, fridge_statuses) : "OK";
        bool matched = (target_status == "EMPTY" && vials[i] == 0) ||
                       (target_status == "EXPIRED" && exp_class == "EXPIRED") ||
                       (target_status == "NEAR-EXPIRY" && exp_class == "NEAR-EXPIRY") ||
                       (target_status == "WARNING" && fridge_status == "WARNING") ||
                       (target_status == "COMPROMISED" && (fridge_status == "COMPROMISED" || fridge_status == "SENSOR-FAIL")) ||
                       (target_status == "OK" && exp_class == "OK" && fridge_status == "OK" && vials[i] >= min_usable_vials);
        if (matched)
            match_indexes[match_count++] = i;
    }
    displaymatches(codes, vials, recv_days, match_indexes, match_count);
    delete[] match_indexes;
}

// displays the smart search sub-menu and runs the chosen search type
// parameters: inventory and temperature arrays, batch_count, current_month, temps_loaded | returns: void
void searchmenu(string *&codes, int *&vials, int *&recv_days, int &batch_count, int current_month, double temps[][readings_per_day], bool repaired[][readings_per_day], int *failed_counts, string *fridge_statuses, bool &temps_loaded)
{
    if (codes == NULL)
        loadinventory(codes, vials, recv_days, batch_count);
    if (batch_count == 0)
    {
        cout << "No inventory batches available to search." << endl;
        return;
    }
    while (true)
    {
        cout << endl << "--- Smart Search ---" << endl;
        cout << "1. Search by Part of Code" << endl << "2. Search by Pattern (? and *)" << endl;
        cout << "3. Search by Vaccine Name" << endl << "4. Search by Status" << endl;
        cout << "5. Back to Main Menu" << endl;
        int choice = getnumber("Enter your choice: ");
        if (choice == 1)
            searchbycode(codes, vials, recv_days, batch_count);
        else if (choice == 2)
            searchbypattern(codes, vials, recv_days, batch_count);
        else if (choice == 3)
            searchbyvaccine(codes, vials, recv_days, batch_count);
        else if (choice == 4)
        {
            if (!temps_loaded)
                loadandrepairtemps(temps, repaired, failed_counts, fridge_statuses, temps_loaded);
            searchbystatus(codes, vials, recv_days, batch_count, current_month, fridge_statuses, temps_loaded);
        }
        else if (choice == 5)
            break;
        else
            cout << "Invalid choice! Please try again." << endl;
    }
}

// module 5 functions

// determines a fridge's status after sensor repair using R5.3 and R5.4 rules
// parameters: repaired temperature row pointer and failed_count | returns: status string
string classifyfridge(double *row_temps, int failed_count)
{
    if (failed_count >= max_failed_readings)
        return "SENSOR-FAIL";
    bool any_unsafe = false;
    int unsafe_streak = 0;
    for (int t = 0; t < readings_per_day; t++)
    {
        if (row_temps[t] > critical_temp_max)
            return "COMPROMISED";
        if (row_temps[t] < safe_temp_min || row_temps[t] > safe_temp_max)
        {
            any_unsafe = true;
            unsafe_streak++;
            if (unsafe_streak >= max_consecutive_unsafe)
                return "COMPROMISED";
        }
        else
            unsafe_streak = 0;
    }
    if (any_unsafe)
        return "WARNING";
    return "OK";
}

// reads temp_log.txt into 2D array, repairs -99 sensor failures, and computes fridge statuses
// parameters: 2D temps, 2D repaired flags, failed_counts, fridge_statuses, temps_loaded | returns: true if loaded
bool loadandrepairtemps(double temps[][readings_per_day], bool repaired[][readings_per_day], int *failed_counts, string *fridge_statuses, bool &temps_loaded)
{
    ifstream temp_file("temp_log.txt");
    if (!temp_file)
    {
        cout << "Error: temp_log.txt not found!" << endl;
        return false;
    }
    double raw_temps[num_fridges][readings_per_day];
    for (int f = 0; f < num_fridges; f++)
    {
        for (int t = 0; t < readings_per_day; t++)
        {
            if (!(temp_file >> raw_temps[f][t]))
            {
                cout << "Error: invalid or incomplete temp_log.txt!" << endl;
                temp_file.close();
                return false;
            }
        }
    }
    temp_file.close();

    for (int f = 0; f < num_fridges; f++)
    {
        failed_counts[f] = 0;
        for (int t = 0; t < readings_per_day; t++)
        {
            temps[f][t] = raw_temps[f][t];
            repaired[f][t] = (raw_temps[f][t] == sensor_fail_val);
            if (repaired[f][t])
                failed_counts[f]++;
        }
        for (int t = 0; t < readings_per_day; t++)
        {
            if (repaired[f][t])
            {
                int left_idx = t - 1;
                while (left_idx >= 0 && repaired[f][left_idx])
                    left_idx--;
                int right_idx = t + 1;
                while (right_idx < readings_per_day && repaired[f][right_idx])
                    right_idx++;
                if (left_idx >= 0 && right_idx < readings_per_day)
                    temps[f][t] = (raw_temps[f][left_idx] + raw_temps[f][right_idx]) / 2.0;
                else if (left_idx >= 0)
                    temps[f][t] = raw_temps[f][left_idx];
                else if (right_idx < readings_per_day)
                    temps[f][t] = raw_temps[f][right_idx];
            }
        }
        fridge_statuses[f] = classifyfridge(temps[f], failed_counts[f]);
    }
    temps_loaded = true;
    return true;
}

// returns the computed status of a given fridge number (1 to 6) for use by other modules
// parameters: fridge_num (1-6) and fridge_statuses array pointer | returns: status string
string getfridgestatus(int fridge_num, string *fridge_statuses)
{
    if (fridge_num < 1 || fridge_num > num_fridges)
        return "UNKNOWN";
    return fridge_statuses[fridge_num - 1];
}

// displays each fridge's min, max, average, failed count, status, day line, and hottest time
// parameters: 2D temps, 2D repaired flags, failed_counts, fridge_statuses | returns: void
void showfridgereport(double temps[][readings_per_day], bool repaired[][readings_per_day], int *failed_counts, string *fridge_statuses)
{
    cout << endl << fixed << setprecision(2);
    cout << left << setw(8) << "Fridge" << setw(8) << "Min" << setw(8) << "Max" << setw(8) << "Avg"
         << setw(8) << "Failed" << setw(14) << "Status" << setw(14) << "Day Line" << endl;
    cout << string(68, '-') << endl;

    for (int f = 0; f < num_fridges; f++)
    {
        double min_temp = temps[f][0], max_temp = temps[f][0], sum_temp = 0.0;
        string day_line = "";
        for (int t = 0; t < readings_per_day; t++)
        {
            if (temps[f][t] < min_temp)
                min_temp = temps[f][t];
            if (temps[f][t] > max_temp)
                max_temp = temps[f][t];
            sum_temp = sum_temp + temps[f][t];

            if (repaired[f][t])
                day_line = day_line + 'r';
            else if (temps[f][t] > critical_temp_max)
                day_line = day_line + '!';
            else if (temps[f][t] > safe_temp_max)
                day_line = day_line + '+';
            else if (temps[f][t] < safe_temp_min)
                day_line = day_line + '-';
            else
                day_line = day_line + '.';
        }
        double avg_temp = (sum_temp / readings_per_day) + round_eps;
        cout << left << setw(8) << (f + 1) << setw(8) << min_temp << setw(8) << max_temp
             << setw(8) << avg_temp << setw(8) << failed_counts[f]
             << setw(14) << getfridgestatus(f + 1, fridge_statuses) << setw(14) << day_line << endl;
    }

    int hottest_slot = 0;
    double hottest_avg = 0.0;
    for (int t = 0; t < readings_per_day; t++)
    {
        double slot_sum = 0.0;
        for (int f = 0; f < num_fridges; f++)
            slot_sum = slot_sum + temps[f][t];
        double slot_avg = slot_sum / num_fridges;
        if (t == 0 || slot_avg > hottest_avg)
        {
            hottest_avg = slot_avg;
            hottest_slot = t;
        }
    }
    int hottest_hour = hottest_slot * hours_per_slot;
    cout << endl << "Hottest time: ";
    if (hottest_hour < 10)
        cout << "0";
    cout << hottest_hour << ":00, average " << (hottest_avg + round_eps) << endl;
}

// module 6 functions

// calculates months remaining until expiry from YYMM dates (R6.1)
// parameters: expiry_yymm and current_month | returns: signed integer months left
int getmonthsleft(int expiry_yymm, int current_month)
{
    int expiry_total = (expiry_yymm / 100) * months_in_year + (expiry_yymm % 100);
    int current_total = (current_month / 100) * months_in_year + (current_month % 100);
    return expiry_total - current_total;
}

// classifies a batch's expiry status from months remaining (R6.2)
// parameters: months_left integer | returns: "EXPIRED", "NEAR-EXPIRY", or "OK"
string getexpiryclass(int months_left)
{
    if (months_left <= 0)
        return "EXPIRED";
    if (months_left <= near_expiry_max)
        return "NEAR-EXPIRY";
    return "OK";
}

// judges whether a batch is usable or quarantined and outputs details through pointers (R6.3, R6.4)
// parameters: code, vial_count, current_month, fridge_statuses, 4 output pointers | returns: true if USABLE
bool checkbatchhealth(string code, int vial_count, int current_month, string *fridge_statuses, int *months_left_out, string *expiry_class_out, string *fridge_status_out, string *reason_out)
{
    string supplier;
    int vaccine_num = 0, expiry_yymm = 0, fridge_num = 0;
    char check_letter = ' ';
    batchdecoder(code, &supplier, &vaccine_num, &expiry_yymm, &fridge_num, &check_letter);

    int months_left = getmonthsleft(expiry_yymm, current_month);
    string expiry_class = getexpiryclass(months_left);
    string fridge_status = getfridgestatus(fridge_num, fridge_statuses);

    *months_left_out = months_left;
    *expiry_class_out = expiry_class;
    *fridge_status_out = fridge_status;

    if (months_left <= 0)
    {
        *reason_out = "EXPIRED";
        return false;
    }
    if (fridge_status == "COMPROMISED")
    {
        *reason_out = "COMPROMISED FRIDGE";
        return false;
    }
    if (fridge_status == "SENSOR-FAIL")
    {
        *reason_out = "SENSOR-FAIL";
        return false;
    }
    if (vial_count < min_usable_vials)
    {
        *reason_out = "EMPTY";
        return false;
    }
    *reason_out = "-";
    return true;
}

// totals usable and quarantined vials per vaccine for Module 6, 8, and 12 (R6.5)
// parameters: inventory pointers, batch_count, current_month, fridge_statuses, output arrays | returns: void
void computehealthsummary(string *codes, int *vials, int batch_count, int current_month, string *fridge_statuses, int *usable_vials, int *quarantined_vials)
{
    for (int v = 0; v < num_vaccines; v++)
    {
        usable_vials[v] = 0;
        quarantined_vials[v] = 0;
    }
    string supplier, exp_class, fridge_status, reason;
    int vaccine_num = 0, expiry_yymm = 0, fridge_num = 0, months_left = 0;
    char check_letter = ' ';
    for (int i = 0; i < batch_count; i++)
    {
        string temp_code = codes[i];
        batchdecoder(temp_code, &supplier, &vaccine_num, &expiry_yymm, &fridge_num, &check_letter);
        bool usable = checkbatchhealth(codes[i], vials[i], current_month, fridge_statuses, &months_left, &exp_class, &fridge_status, &reason);
        if (usable)
            usable_vials[vaccine_num - 1] = usable_vials[vaccine_num - 1] + vials[i];
        else
            quarantined_vials[vaccine_num - 1] = quarantined_vials[vaccine_num - 1] + vials[i];
    }
}

// displays the batch health table and per-vaccine usable/quarantined summary (R6.4, R6.5)
// parameters: inventory pointers, batch_count, current_month, temp arrays, temps_loaded | returns: void
void showstockhealth(string *&codes, int *&vials, int *&recv_days, int &batch_count, int current_month, double temps[][readings_per_day], bool repaired[][readings_per_day], int *failed_counts, string *fridge_statuses, bool &temps_loaded)
{
    if (codes == NULL && !loadinventory(codes, vials, recv_days, batch_count))
        return;
    if (!temps_loaded && !loadandrepairtemps(temps, repaired, failed_counts, fridge_statuses, temps_loaded))
        return;
    if (batch_count == 0)
    {
        cout << "No inventory batches loaded." << endl;
        return;
    }

    cout << endl << left << setw(20) << "Code" << setw(10) << "Months" << setw(14) << "Expiry"
         << setw(14) << "Fridge" << setw(14) << "Health" << setw(20) << "Reason" << endl;
    cout << string(92, '-') << endl;

    int months_left = 0;
    string exp_class, fridge_status, reason;
    for (int i = 0; i < batch_count; i++)
    {
        bool usable = checkbatchhealth(codes[i], vials[i], current_month, fridge_statuses, &months_left, &exp_class, &fridge_status, &reason);
        cout << left << setw(20) << codes[i] << setw(10) << months_left << setw(14) << exp_class
             << setw(14) << fridge_status << setw(14) << (usable ? "USABLE" : "QUARANTINED")
             << setw(20) << reason << endl;
    }

    int usable_vials[num_vaccines], quarantined_vials[num_vaccines];
    computehealthsummary(codes, vials, batch_count, current_month, fridge_statuses, usable_vials, quarantined_vials);

    cout << endl << left << setw(22) << "Vaccine" << setw(14) << "Usable Vials" << setw(14) << "Usable Doses"
         << setw(14) << "Quar. Vials" << setw(14) << "Quar. Doses" << endl;
    cout << string(78, '-') << endl;
    for (int v = 0; v < num_vaccines; v++)
    {
        cout << left << setw(22) << vaccine_names[v]
             << setw(14) << usable_vials[v] << setw(14) << (usable_vials[v] * doses_per_vial[v])
             << setw(14) << quarantined_vials[v] << setw(14) << (quarantined_vials[v] * doses_per_vial[v]) << endl;
    }
}

// module 7 functions

// reads bhus.txt, computes priority scores, and sorts serving_order (R7.1, R7.2)
// parameters: BHU parallel arrays and serving_order array | returns: true if loaded
bool loadbhus(string *bhu_names, int *bhu_pops, int *bhu_days, int *bhu_scores, int *serving_order)
{
    ifstream bhu_file("bhus.txt");
    if (!bhu_file)
    {
        cout << "Error: bhus.txt not found!" << endl;
        return false;
    }
    bool seen[num_bhus];
    for (int i = 0; i < num_bhus; i++)
        seen[i] = false;

    int bhu_id = 0, pop = 0, days = 0, loaded = 0;
    string name;
    while (bhu_file >> bhu_id >> name >> pop >> days)
    {
        if (bhu_id >= 1 && bhu_id <= num_bhus && !seen[bhu_id - 1])
        {
            int idx = bhu_id - 1;
            bhu_names[idx] = name;
            bhu_pops[idx] = pop;
            bhu_days[idx] = days;
            bhu_scores[idx] = (pop / pop_divisor) + (days_weight * days);
            seen[idx] = true;
            loaded++;
        }
    }
    bhu_file.close();
    if (loaded < num_bhus)
    {
        cout << "Error: bhus.txt is incomplete!" << endl;
        return false;
    }

    for (int i = 0; i < num_bhus; i++)
        serving_order[i] = i;

    for (int i = 0; i < num_bhus - 1; i++)
    {
        int best = i;
        for (int j = i + 1; j < num_bhus; j++)
        {
            int cur_b = serving_order[j];
            int best_b = serving_order[best];
            if (bhu_scores[cur_b] > bhu_scores[best_b] ||
                (bhu_scores[cur_b] == bhu_scores[best_b] && cur_b < best_b))
                best = j;
        }
        int temp = serving_order[i];
        serving_order[i] = serving_order[best];
        serving_order[best] = temp;
    }
    return true;
}

// reads requests.txt into 2D doses array (summing duplicates) and computes vials needed (R7.3-R7.5)
// parameters: 2D demand_doses and demand_vials arrays | returns: true if loaded
bool loadrequests(int demand_doses[][num_vaccines], int demand_vials[][num_vaccines])
{
    ifstream req_file("requests.txt");
    if (!req_file)
    {
        cout << "Error: requests.txt not found!" << endl;
        return false;
    }
    for (int b = 0; b < num_bhus; b++)
        for (int v = 0; v < num_vaccines; v++)
        {
            demand_doses[b][v] = 0;
            demand_vials[b][v] = 0;
        }

    int bhu_id = 0, vaccine_num = 0, doses = 0, line_count = 0;
    while (line_count < max_request_lines && req_file >> bhu_id >> vaccine_num >> doses)
    {
        line_count++;
        if (bhu_id >= 1 && bhu_id <= num_bhus && vaccine_num >= 1 && vaccine_num <= num_vaccines && doses > 0)
            demand_doses[bhu_id - 1][vaccine_num - 1] = demand_doses[bhu_id - 1][vaccine_num - 1] + doses;
    }
    req_file.close();

    for (int b = 0; b < num_bhus; b++)
    {
        for (int v = 0; v < num_vaccines; v++)
        {
            if (demand_doses[b][v] > 0)
                demand_vials[b][v] = (demand_doses[b][v] + doses_per_vial[v] - 1) / doses_per_vial[v];
        }
    }
    return true;
}

// loads both bhus.txt and requests.txt and sets the bhus_loaded flag for later modules
// parameters: BHU arrays, 2D demand arrays, bhus_loaded by ref | returns: true if both loaded
bool loadbhuanddemand(string *bhu_names, int *bhu_pops, int *bhu_days, int *bhu_scores, int *serving_order, int demand_doses[][num_vaccines], int demand_vials[][num_vaccines], bool &bhus_loaded)
{
    if (!loadbhus(bhu_names, bhu_pops, bhu_days, bhu_scores, serving_order))
        return false;
    if (!loadrequests(demand_doses, demand_vials))
        return false;
    bhus_loaded = true;
    return true;
}

// prints a 2D BHU-by-vaccine demand table with row totals and column totals (R7.6)
// parameters: table title, bhu_names, serving_order, 2D values array | returns: void
void printdemandtable(string title, string *bhu_names, int *serving_order, int table[][num_vaccines])
{
    cout << endl << "--- " << title << " ---" << endl;
    cout << left << setw(12) << "BHU" << setw(10) << "BCG" << setw(10) << "OPV"
         << setw(12) << "Penta" << setw(10) << "Measles" << setw(10) << "TT" << setw(10) << "Total" << endl;
    cout << string(74, '-') << endl;

    int col_totals[num_vaccines];
    for (int v = 0; v < num_vaccines; v++)
        col_totals[v] = 0;
    int grand_total = 0;

    for (int s = 0; s < num_bhus; s++)
    {
        int b = serving_order[s];
        int row_total = 0;
        cout << left << setw(12) << bhu_names[b];
        for (int v = 0; v < num_vaccines; v++)
        {
            int width = (v == 2) ? 12 : 10;
            cout << setw(width) << table[b][v];
            row_total = row_total + table[b][v];
            col_totals[v] = col_totals[v] + table[b][v];
        }
        grand_total = grand_total + row_total;
        cout << setw(10) << row_total << endl;
    }

    cout << string(74, '-') << endl;
    cout << left << setw(12) << "Total";
    for (int v = 0; v < num_vaccines; v++)
    {
        int width = (v == 2) ? 12 : 10;
        cout << setw(width) << col_totals[v];
    }
    cout << setw(10) << grand_total << endl;
}

// loads and displays BHU serving order, doses demand table, and vials demand table (R7.6)
// parameters: BHU arrays, 2D demand arrays, bhus_loaded by ref | returns: void
void showbhudemand(string *bhu_names, int *bhu_pops, int *bhu_days, int *bhu_scores, int *serving_order, int demand_doses[][num_vaccines], int demand_vials[][num_vaccines], bool &bhus_loaded)
{
    if (!loadbhuanddemand(bhu_names, bhu_pops, bhu_days, bhu_scores, serving_order, demand_doses, demand_vials, bhus_loaded))
        return;

    cout << endl << "--- BHU Serving Order ---" << endl;
    cout << left << setw(8) << "Order" << setw(8) << "Index" << setw(14) << "BHU Name"
         << setw(14) << "Population" << setw(10) << "Days" << setw(10) << "Score" << endl;
    cout << string(64, '-') << endl;

    for (int s = 0; s < num_bhus; s++)
    {
        int b = serving_order[s];
        cout << left << setw(8) << (s + 1) << setw(8) << (b + 1) << setw(14) << bhu_names[b]
             << setw(14) << bhu_pops[b] << setw(10) << bhu_days[b] << setw(10) << bhu_scores[b] << endl;
    }

    printdemandtable("Demand Table (Doses)", bhu_names, serving_order, demand_doses);
    printdemandtable("Demand Table (Vials)", bhu_names, serving_order, demand_vials);
}

// module 8 functions

// converts a non-negative integer to a string without sstream or C++11 to_string
// parameters: integer value | returns: string representation of num
string inttostring(int num)
{
    if (num == 0)
        return "0";
    string digits = "";
    while (num > 0)
    {
        char ch = '0' + (num % 10);
        digits = ch + digits;
        num = num / 10;
    }
    return digits;
}

// checks if allocation_YYMM.txt already exists; if so, refuses and shows its contents (R8.1)
// parameters: filename string and current_month | returns: true if file already exists
bool showexistingallocation(string filename, int current_month)
{
    ifstream existing_file(filename.c_str());
    if (!existing_file)
        return false;
    cout << endl << "Allocation already exists for month " << current_month << ". Showing " << filename << ":" << endl << endl;
    string line;
    while (getline(existing_file, line))
        cout << line << endl;
    existing_file.close();
    return true;
}

// collects usable batches of one vaccine and sorts indexes by R8.5 taking order
// parameters: inventory pointers, batch_count, current_month, fridge_statuses, vaccine, cand_idx | returns: count
int collectvaccinebatches(string *codes, int *vials, int *recv_days, int batch_count, int current_month, string *fridge_statuses, int target_vaccine, int *cand_idx)
{
    int cand_count = 0;
    int cand_warn[max_batches], cand_exp[max_batches];
    string supplier, exp_class, fridge_status, reason;
    int vaccine_num = 0, expiry_yymm = 0, fridge_num = 0, months_left = 0;
    char check_letter = ' ';

    for (int i = 0; i < batch_count && cand_count < max_batches; i++)
    {
        string temp_code = codes[i];
        batchdecoder(temp_code, &supplier, &vaccine_num, &expiry_yymm, &fridge_num, &check_letter);
        if (vaccine_num - 1 != target_vaccine)
            continue;
        if (checkbatchhealth(codes[i], vials[i], current_month, fridge_statuses, &months_left, &exp_class, &fridge_status, &reason))
        {
            cand_idx[cand_count] = i;
            cand_warn[cand_count] = (fridge_status == "WARNING") ? 1 : 0;
            cand_exp[cand_count] = expiry_yymm;
            cand_count++;
        }
    }

    for (int i = 0; i < cand_count - 1; i++)
    {
        int best = i;
        for (int j = i + 1; j < cand_count; j++)
        {
            bool better = false;
            if (cand_warn[j] > cand_warn[best])
                better = true;
            else if (cand_warn[j] == cand_warn[best] && cand_exp[j] < cand_exp[best])
                better = true;
            else if (cand_warn[j] == cand_warn[best] && cand_exp[j] == cand_exp[best] && recv_days[cand_idx[j]] < recv_days[cand_idx[best]])
                better = true;
            if (better)
                best = j;
        }
        int tmp_i = cand_idx[i], tmp_w = cand_warn[i], tmp_e = cand_exp[i];
        cand_idx[i] = cand_idx[best]; cand_warn[i] = cand_warn[best]; cand_exp[i] = cand_exp[best];
        cand_idx[best] = tmp_i; cand_warn[best] = tmp_w; cand_exp[best] = tmp_e;
    }
    return cand_count;
}

// applies R8.4 allocation status rules and sets vials to give through pointer parameter
// parameters: needed vials, available vials above reserve, to_give pointer | returns: status string
string decideallocation(int needed, int avail, int *to_give)
{
    if (avail >= needed)
    {
        *to_give = needed;
        return "FULL";
    }
    if (avail <= 0)
    {
        *to_give = 0;
        return "STOCK-OUT";
    }
    if (avail < needed / min_partial_divisor)
    {
        *to_give = 0;
        return "DEFERRED";
    }
    *to_give = avail;
    return "PARTIAL";
}

// takes vials from sorted candidate batches without changing real stock and builds batch summary (R8.5, R8.6)
// parameters: codes, batch_rem, batch_given, cand_idx, cand_count, to_give | returns: batches-used string
string takefrombatches(string *codes, int *batch_rem, int *batch_given, int *cand_idx, int cand_count, int to_give)
{
    if (to_give <= 0)
        return "None";
    int remaining = to_give;
    string used_text = "";
    for (int k = 0; k < cand_count && remaining > 0; k++)
    {
        int idx = cand_idx[k];
        if (batch_rem[idx] <= 0)
            continue;
        int take = (batch_rem[idx] < remaining) ? batch_rem[idx] : remaining;
        batch_rem[idx] = batch_rem[idx] - take;
        batch_given[idx] = batch_given[idx] + take;
        remaining = remaining - take;
        if (!used_text.empty())
            used_text = used_text + ", ";
        used_text = used_text + codes[idx] + "(" + inttostring(take) + ")";
    }
    return used_text;
}

// writes the reserve list and full allocation table to screen or file (R8.7)
// parameters: output stream, current_month, reserve, BHU/demand/allocation arrays | returns: void
void printallocplan(ostream &out, int current_month, int *alloc_reserve, string *bhu_names, int *serving_order, int demand_doses[][num_vaccines], int demand_vials[][num_vaccines], int alloc_given[][num_vaccines], string alloc_status[][num_vaccines], string alloc_batches[][num_vaccines])
{
    out << "=== Monthly Allocation Plan (Month " << current_month << ") ===" << endl;
    out << "Reserve Kept Back (" << reserve_percent << "% of usable vials):" << endl;
    for (int v = 0; v < num_vaccines; v++)
        out << "  " << left << setw(22) << vaccine_names[v] << ": " << alloc_reserve[v] << " vials" << endl;

    out << endl << left << setw(11) << "BHU" << setw(21) << "Vaccine" << setw(8) << "Doses"
        << setw(8) << "Needed" << setw(8) << "Given" << setw(12) << "Status" << "Batches Used" << endl;
    out << string(104, '-') << endl;

    for (int s = 0; s < num_bhus; s++)
    {
        int b = serving_order[s];
        for (int v = 0; v < num_vaccines; v++)
        {
            if (demand_vials[b][v] == 0)
                continue;
            out << left << setw(11) << bhu_names[b] << setw(21) << vaccine_names[v]
                << setw(8) << demand_doses[b][v] << setw(8) << demand_vials[b][v]
                << setw(8) << alloc_given[b][v] << setw(12) << alloc_status[b][v]
                << alloc_batches[b][v] << endl;
        }
    }
}

// runs the monthly allocation engine, stores plan in arrays, displays it, and writes allocation_YYMM.txt (R8.1-R8.7)
// parameters: inventory, temp, BHU/demand, allocation arrays, audit_serial, logged_user | returns: void
void runallocation(string *&codes, int *&vials, int *&recv_days, int &batch_count, int current_month, double temps[][readings_per_day], bool repaired[][readings_per_day], int *failed_counts, string *fridge_statuses, bool &temps_loaded, string *bhu_names, int *bhu_pops, int *bhu_days, int *bhu_scores, int *serving_order, int demand_doses[][num_vaccines], int demand_vials[][num_vaccines], bool &bhus_loaded, int *alloc_reserve, int alloc_given[][num_vaccines], string alloc_status[][num_vaccines], string alloc_batches[][num_vaccines], int *batch_given, bool &alloc_done, int &audit_serial, string logged_user)
{
    string filename = "allocation_" + inttostring(current_month) + ".txt";
    if (showexistingallocation(filename, current_month))
        return;
    if ((codes == NULL && !loadinventory(codes, vials, recv_days, batch_count)) ||
        (!temps_loaded && !loadandrepairtemps(temps, repaired, failed_counts, fridge_statuses, temps_loaded)) ||
        (!bhus_loaded && !loadbhuanddemand(bhu_names, bhu_pops, bhu_days, bhu_scores, serving_order, demand_doses, demand_vials, bhus_loaded)))
        return;

    int usable_vials[num_vaccines], quarantined_vials[num_vaccines], avail_vials[num_vaccines];
    computehealthsummary(codes, vials, batch_count, current_month, fridge_statuses, usable_vials, quarantined_vials);
    for (int v = 0; v < num_vaccines; v++)
    {
        alloc_reserve[v] = (usable_vials[v] * reserve_percent) / percent_base;
        avail_vials[v] = usable_vials[v] - alloc_reserve[v];
    }

    int batch_rem[max_batches], cand_idx[num_vaccines][max_batches], cand_counts[num_vaccines];
    int safe_count = (batch_count < max_batches) ? batch_count : max_batches;
    for (int i = 0; i < safe_count; i++)
    {
        batch_rem[i] = vials[i];
        batch_given[i] = 0;
    }
    for (int v = 0; v < num_vaccines; v++)
        cand_counts[v] = collectvaccinebatches(codes, vials, recv_days, safe_count, current_month, fridge_statuses, v, cand_idx[v]);

    for (int s = 0; s < num_bhus; s++)
    {
        int b = serving_order[s];
        for (int v = 0; v < num_vaccines; v++)
        {
            int needed = demand_vials[b][v], to_give = 0;
            if (needed == 0)
            {
                alloc_given[b][v] = 0; alloc_status[b][v] = "-"; alloc_batches[b][v] = "None";
                continue;
            }
            alloc_status[b][v] = decideallocation(needed, avail_vials[v], &to_give);
            alloc_given[b][v] = to_give;
            avail_vials[v] = avail_vials[v] - to_give;
            alloc_batches[b][v] = takefrombatches(codes, batch_rem, batch_given, cand_idx[v], cand_counts[v], to_give);
        }
    }

    ofstream alloc_file(filename.c_str());
    if (!alloc_file)
    {
        cout << "Error: could not write " << filename << "!" << endl;
        return;
    }
    printallocplan(alloc_file, current_month, alloc_reserve, bhu_names, serving_order, demand_doses, demand_vials, alloc_given, alloc_status, alloc_batches);
    alloc_file.close();
    cout << endl;
    printallocplan(cout, current_month, alloc_reserve, bhu_names, serving_order, demand_doses, demand_vials, alloc_given, alloc_status, alloc_batches);
    logaction(audit_serial, logged_user, "ALLOCATE", "Month " + inttostring(current_month) + " saved to " + filename);
    cout << endl << "Allocation plan saved to " << filename << " (inventory stock unchanged)." << endl;
    alloc_done = true;
}

// module 9 functions

// recursively searches all box combinations to minimize box count, then empty places (R9.3, R9.4)
// parameters: size_idx, remaining, cur_boxes, capacities, cur/best arrays, min pointers | returns: void
void searchboxes(int size_idx, int remaining, int cur_boxes, int *box_caps, int *cur_counts, int *best_counts, int *min_boxes, int *min_empty)
{
    if (*min_boxes != -1 && cur_boxes > *min_boxes)
        return;

    int cap = box_caps[size_idx];
    if (size_idx == num_box_sizes - 1)
    {
        int need = 0;
        if (remaining > 0)
            need = (remaining + cap - 1) / cap;
        int total_boxes = cur_boxes + need;
        int empty_places = need * cap - remaining;
        if (*min_boxes == -1 || total_boxes < *min_boxes ||
            (total_boxes == *min_boxes && empty_places < *min_empty))
        {
            *min_boxes = total_boxes;
            *min_empty = empty_places;
            for (int i = 0; i < num_box_sizes - 1; i++)
                best_counts[i] = cur_counts[i];
            best_counts[size_idx] = need;
        }
        return;
    }

    int max_take = 0;
    if (remaining > 0)
        max_take = (remaining + cap - 1) / cap;
    for (int count = 0; count <= max_take; count++)
    {
        if (*min_boxes != -1 && cur_boxes + count > *min_boxes)
            break;
        cur_counts[size_idx] = count;
        searchboxes(size_idx + 1, remaining - count * cap, cur_boxes + count, box_caps, cur_counts, best_counts, min_boxes, min_empty);
    }
}

// wrapper that runs recursive box packing and returns best counts, total boxes, and empty places (R9.1, R9.3, R9.4)
// parameters: total_vials, best_counts array, total_boxes_out and empty_places_out pointers | returns: void
void findbestboxes(int total_vials, int *best_counts, int *total_boxes_out, int *empty_places_out)
{
    for (int i = 0; i < num_box_sizes; i++)
        best_counts[i] = 0;
    if (total_vials <= 0)
    {
        *total_boxes_out = 0;
        *empty_places_out = 0;
        return;
    }
    int box_caps[num_box_sizes] = {box_large_cap, box_medium_cap, box_small_cap};
    int cur_counts[num_box_sizes] = {0, 0, 0};
    int min_boxes = -1, min_empty = -1;
    searchboxes(0, total_vials, 0, box_caps, cur_counts, best_counts, &min_boxes, &min_empty);
    *total_boxes_out = min_boxes;
    *empty_places_out = min_empty;
}

// formats a 3-element box count array as readable text (e.g. "1 Large, 2 Medium")
// parameters: box_counts array pointer | returns: formatted string
string formatboxplan(int *box_counts)
{
    string size_labels[num_box_sizes] = {"Large", "Medium", "Small"};
    string text = "";
    for (int i = 0; i < num_box_sizes; i++)
    {
        if (box_counts[i] > 0)
        {
            if (!text.empty())
                text = text + ", ";
            text = text + inttostring(box_counts[i]) + " " + size_labels[i];
        }
    }
    if (text.empty())
        return "None";
    return text;
}

// prints the cold box packing plan for every BHU receiving vials, separating OPV from other vaccines (R9.2, R9.5)
// parameters: output stream, bhu_names, serving_order, 2D alloc_given | returns: void
void printbhuboxes(ostream &out, string *bhu_names, int *serving_order, int alloc_given[][num_vaccines])
{
    out << "=== Cold Box Packing Plan ===" << endl;
    out << left << setw(12) << "BHU" << setw(10) << "Group" << setw(8) << "Vials"
        << setw(28) << "Boxes Needed" << setw(10) << "Total" << "Empty Places" << endl;
    out << string(80, '-') << endl;

    bool any_receiving = false;
    for (int s = 0; s < num_bhus; s++)
    {
        int b = serving_order[s];
        int opv_vials = alloc_given[b][opv_vaccine_idx];
        int other_vials = 0;
        for (int v = 0; v < num_vaccines; v++)
            if (v != opv_vaccine_idx)
                other_vials = other_vials + alloc_given[b][v];

        if (opv_vials == 0 && other_vials == 0)
            continue;
        any_receiving = true;

        int opv_boxes[num_box_sizes], other_boxes[num_box_sizes];
        int opv_total = 0, opv_empty = 0, other_total = 0, other_empty = 0;
        findbestboxes(opv_vials, opv_boxes, &opv_total, &opv_empty);
        findbestboxes(other_vials, other_boxes, &other_total, &other_empty);

        out << left << setw(12) << bhu_names[b] << setw(10) << "OPV" << setw(8) << opv_vials
            << setw(28) << formatboxplan(opv_boxes) << setw(10) << opv_total << opv_empty << endl;
        out << left << setw(12) << "" << setw(10) << "Other" << setw(8) << other_vials
            << setw(28) << formatboxplan(other_boxes) << setw(10) << other_total << other_empty << endl;
    }
    if (!any_receiving)
        out << "No BHUs are receiving vials in the current allocation plan." << endl;
}

// lets the user type any vial count and shows the optimal cold box combination (R9.6)
// parameters: none | returns: void
void runboxcalculator()
{
    int vials_input = getnumber("Enter number of vials to pack: ");
    int best_counts[num_box_sizes];
    int total_boxes = 0, empty_places = 0;
    findbestboxes(vials_input, best_counts, &total_boxes, &empty_places);

    cout << "Vials: " << vials_input << " | Best boxes: " << formatboxplan(best_counts)
         << " | Total boxes: " << total_boxes << " | Empty places: " << empty_places << endl;
}

// displays the Cold Box Packing sub-menu for BHU packing plan and box calculator (R9.5, R9.6)
// parameters: bhu_names, serving_order, alloc_given, alloc_done | returns: void
void packingmenu(string *bhu_names, int *serving_order, int alloc_given[][num_vaccines], bool alloc_done)
{
    while (true)
    {
        cout << endl << "--- Cold Box Packing ---" << endl;
        cout << "1. Show BHU Packing Plan (from Allocation)" << endl;
        cout << "2. Cold Box Calculator (any number of vials)" << endl;
        cout << "3. Back to Main Menu" << endl;
        int choice = getnumber("Enter your choice: ");
        if (choice == 1)
        {
            if (!alloc_done)
                cout << "Please run Allocation Engine (Module 8) first!" << endl;
            else
            {
                cout << endl;
                printbhuboxes(cout, bhu_names, serving_order, alloc_given);
            }
        }
        else if (choice == 2)
            runboxcalculator();
        else if (choice == 3)
            break;
        else
            cout << "Invalid choice! Please try again." << endl;
    }
}

// module 10 functions

// reads the 6x6 road distance table from distances.txt into a 2D array (R10.1)
// parameters: 2D distances array | returns: true if file loaded completely
bool loaddistances(int distances[][num_locations])
{
    ifstream dist_file("distances.txt");
    if (!dist_file)
    {
        cout << "Error: distances.txt not found!" << endl;
        return false;
    }
    for (int r = 0; r < num_locations; r++)
    {
        for (int c = 0; c < num_locations; c++)
        {
            if (!(dist_file >> distances[r][c]))
            {
                cout << "Error: invalid or incomplete distances.txt!" << endl;
                dist_file.close();
                return false;
            }
        }
    }
    dist_file.close();
    return true;
}

// compares two equal-length routes by priority order of stops (R10.4)
// parameters: cur_route, best_route, stop_count, prio_rank array | returns: true if cur_route wins tie
bool betterrouteorder(int *cur_route, int *best_route, int stop_count, int *prio_rank)
{
    for (int i = 0; i < stop_count; i++)
    {
        if (prio_rank[cur_route[i]] < prio_rank[best_route[i]])
            return true;
        if (prio_rank[cur_route[i]] > prio_rank[best_route[i]])
            return false;
    }
    return false;
}

// recursively tries every stop order from Depot and back to find shortest route (R10.3, R10.4)
// parameters: step, stop_count, stops, used, cur_route, cur_km, distances, prio_rank, best_route, best_km | returns: void
void searchroute(int step, int stop_count, int *stops, bool *used, int *cur_route, int cur_km, int distances[][num_locations], int *prio_rank, int *best_route, int *best_km)
{
    if (step == stop_count)
    {
        int total_km = cur_km + distances[cur_route[step - 1] + 1][0];
        if (*best_km == -1 || total_km < *best_km ||
            (total_km == *best_km && betterrouteorder(cur_route, best_route, stop_count, prio_rank)))
        {
            *best_km = total_km;
            for (int i = 0; i < stop_count; i++)
                best_route[i] = cur_route[i];
        }
        return;
    }

    for (int i = 0; i < stop_count; i++)
    {
        if (!used[i])
        {
            used[i] = true;
            cur_route[step] = stops[i];
            int prev_loc = (step == 0) ? 0 : (cur_route[step - 1] + 1);
            int leg_km = distances[prev_loc][stops[i] + 1];
            searchroute(step + 1, stop_count, stops, used, cur_route, cur_km + leg_km, distances, prio_rank, best_route, best_km);
            used[i] = false;
        }
    }
}

// runs recursive route search for a set of stops and returns trip hours (R10.3, R10.5)
// parameters: stops, stop_count, distances, prio_rank, best_route, best_km_out | returns: trip hours
double findbestroute(int *stops, int stop_count, int distances[][num_locations], int *prio_rank, int *best_route, int *best_km_out)
{
    bool used[num_bhus];
    int cur_route[num_bhus];
    for (int i = 0; i < num_bhus; i++)
        used[i] = false;
    *best_km_out = -1;
    searchroute(0, stop_count, stops, used, cur_route, 0, distances, prio_rank, best_route, best_km_out);
    return (*best_km_out / van_speed_kmph) + (hours_per_stop * stop_count);
}

// groups receiving BHUs into van trips under capacity and hour limits with optimal routes (R10.2-R10.5)
// parameters: serving_order, alloc_given, distances, trip output arrays, trip_count_out, total_km_out | returns: void
void plantrips(int *serving_order, int alloc_given[][num_vaccines], int distances[][num_locations], int trip_stops[][num_bhus], int *trip_stop_counts, int *trip_vials, int *trip_km, double *trip_hours, bool *trip_special, int *trip_count_out, int *total_km_out)
{
    int waiting_bhus[num_bhus], waiting_vials[num_bhus], prio_rank[num_bhus], wait_count = 0;
    for (int s = 0; s < num_bhus; s++)
    {
        int b = serving_order[s];
        prio_rank[b] = s;
        int sum_vials = 0;
        for (int v = 0; v < num_vaccines; v++)
            sum_vials = sum_vials + alloc_given[b][v];
        if (sum_vials > 0)
        {
            waiting_bhus[wait_count] = b;
            waiting_vials[wait_count] = sum_vials;
            wait_count++;
        }
    }

    int trip_count = 0, total_km = 0, next_pos = 0;
    while (next_pos < wait_count && trip_count < max_trips)
    {
        int stops[num_bhus], stop_count = 0, vials_sum = 0;
        while (next_pos < wait_count && (stop_count == 0 || vials_sum + waiting_vials[next_pos] <= max_van_vials))
        {
            stops[stop_count] = waiting_bhus[next_pos];
            vials_sum = vials_sum + waiting_vials[next_pos];
            stop_count++;
            next_pos++;
        }

        int best_route[num_bhus], best_km = -1;
        double hours = findbestroute(stops, stop_count, distances, prio_rank, best_route, &best_km);
        while (stop_count > 1 && hours > max_trip_hours)
        {
            next_pos--;
            vials_sum = vials_sum - waiting_vials[next_pos];
            stop_count--;
            hours = findbestroute(stops, stop_count, distances, prio_rank, best_route, &best_km);
        }

        for (int i = 0; i < stop_count; i++)
            trip_stops[trip_count][i] = best_route[i];
        trip_stop_counts[trip_count] = stop_count;
        trip_vials[trip_count] = vials_sum;
        trip_km[trip_count] = best_km;
        trip_hours[trip_count] = hours;
        trip_special[trip_count] = (stop_count == 1 && hours > max_trip_hours);
        total_km = total_km + best_km;
        trip_count++;
    }
    *trip_count_out = trip_count;
    *total_km_out = total_km;
}

// prints all planned van trips with ordered stops, vials, km, hours, and marks (R10.6)
// parameters: output stream, current_month, bhu_names, trip arrays, trip_count, total_km | returns: void
void printtrips(ostream &out, int current_month, string *bhu_names, int trip_stops[][num_bhus], int *trip_stop_counts, int *trip_vials, int *trip_km, double *trip_hours, bool *trip_special, int trip_count, int total_km)
{
    out << "=== Van Trip and Route Plan (Month " << current_month << ") ===" << endl;
    out << fixed << setprecision(2);
    for (int t = 0; t < trip_count; t++)
    {
        out << "Trip " << (t + 1) << ": Depot";
        for (int i = 0; i < trip_stop_counts[t]; i++)
            out << " -> " << bhu_names[trip_stops[t][i]];
        out << " -> Depot" << endl;
        out << "  Vials: " << trip_vials[t] << " | Distance: " << trip_km[t]
            << " km | Time: " << trip_hours[t] << " hrs";
        if (trip_special[t])
            out << " | SPECIAL VAN";
        out << endl;
    }
    out << "Total Distance Driven: " << total_km << " km" << endl;
}

// confirms dispatch, subtracts given vials, saves inventory.txt, and writes dispatch_YYMM.txt (R10.7)
// parameters: inventory, current_month, BHU/allocation/trip arrays, dispatch_done | returns: void
void confirmdispatch(string *codes, int *vials, int *recv_days, int batch_count, int current_month, string *bhu_names, int *serving_order, int alloc_given[][num_vaccines], int *batch_given, int trip_stops[][num_bhus], int *trip_stop_counts, int *trip_vials, int *trip_km, double *trip_hours, bool *trip_special, int trip_count, int total_km, bool &dispatch_done, int &audit_serial, string logged_user)
{
    string filename = "dispatch_" + inttostring(current_month) + ".txt";
    ifstream check_file(filename.c_str());
    if (dispatch_done || check_file)
    {
        if (check_file)
            check_file.close();
        cout << endl << "Dispatch has already been confirmed for month " << current_month << " (" << filename << ")." << endl;
        return;
    }

    string confirm;
    cout << endl << "Confirm dispatch and subtract vials from inventory? (Y/N): ";
    getline(cin, confirm);
    if (confirm.empty() || toupper(confirm[0]) != 'Y')
    {
        cout << "Dispatch cancelled. Inventory unchanged." << endl;
        return;
    }

    int safe_count = (batch_count < max_batches) ? batch_count : max_batches;
    for (int i = 0; i < safe_count; i++)
    {
        vials[i] = vials[i] - batch_given[i];
        if (vials[i] < 0)
            vials[i] = 0;
    }
    if (!saveinventory(codes, vials, recv_days, batch_count))
        return;

    ofstream dispatch_file(filename.c_str());
    if (!dispatch_file)
    {
        cout << "Error: could not write " << filename << "!" << endl;
        return;
    }
    printbhuboxes(dispatch_file, bhu_names, serving_order, alloc_given);
    dispatch_file << endl;
    printtrips(dispatch_file, current_month, bhu_names, trip_stops, trip_stop_counts, trip_vials, trip_km, trip_hours, trip_special, trip_count, total_km);
    dispatch_file.close();
    dispatch_done = true;
    logaction(audit_serial, logged_user, "DISPATCH", "Month " + inttostring(current_month) + " (" + inttostring(total_km) + " km) saved to " + filename);
    cout << "Dispatch confirmed! Inventory updated and plan saved to " << filename << "." << endl;
}

// runs Module 10 trip planner, displays trips, and calls dispatch confirmation (R10.1-R10.7)
// parameters: inventory, current_month, BHU/allocation arrays, total_km_driven, dispatch_done | returns: void
void rundispatch(string *codes, int *vials, int *recv_days, int batch_count, int current_month, string *bhu_names, int *serving_order, int alloc_given[][num_vaccines], int *batch_given, bool alloc_done, int &total_km_driven, bool &dispatch_done, int &audit_serial, string logged_user)
{
    if (!alloc_done)
    {
        cout << "Please run Allocation Engine (Module 8) first!" << endl;
        return;
    }
    int distances[num_locations][num_locations];
    if (!loaddistances(distances))
        return;

    int trip_stops[max_trips][num_bhus], trip_stop_counts[max_trips], trip_vials[max_trips], trip_km[max_trips];
    double trip_hours[max_trips];
    bool trip_special[max_trips];
    int trip_count = 0, total_km = 0;

    plantrips(serving_order, alloc_given, distances, trip_stops, trip_stop_counts, trip_vials, trip_km, trip_hours, trip_special, &trip_count, &total_km);
    if (trip_count == 0)
    {
        cout << "No BHUs are receiving vials. No trips needed." << endl;
        total_km_driven = 0;
        return;
    }

    total_km_driven = total_km;
    cout << endl;
    printtrips(cout, current_month, bhu_names, trip_stops, trip_stop_counts, trip_vials, trip_km, trip_hours, trip_special, trip_count, total_km);
    confirmdispatch(codes, vials, recv_days, batch_count, current_month, bhu_names, serving_order, alloc_given, batch_given, trip_stops, trip_stop_counts, trip_vials, trip_km, trip_hours, trip_special, trip_count, total_km, dispatch_done, audit_serial, logged_user);
}

// module 11 functions

// formats a serial number as T0001, T0002, etc. (R11.1)
// parameters: serial_num integer | returns: formatted serial string
string formatserial(int serial_num)
{
    string num_str = inttostring(serial_num);
    while ((int)num_str.length() < serial_digits)
        num_str = "0" + num_str;
    return "T" + num_str;
}

// reads audit_log.txt and returns the serial number from its last valid entry (R11.2)
// parameters: none | returns: last used serial integer (0 if file missing or empty)
int loadlastserial()
{
    ifstream log_file("audit_log.txt");
    if (!log_file)
        return 0;
    string line, last_line = "";
    while (getline(log_file, line))
    {
        while (!line.empty() && (line[line.length() - 1] == '\r' || isspace(line[line.length() - 1])))
            line.erase(line.length() - 1);
        if (line.length() >= 2 && line[0] == 'T' && isdigit(line[1]))
            last_line = line;
    }
    log_file.close();
    if (last_line.empty())
        return 0;
    int serial = 0;
    for (int i = 1; i < (int)last_line.length() && isdigit(last_line[i]); i++)
        serial = serial * 10 + (last_line[i] - '0');
    return serial;
}

// appends one pipe-separated entry to audit_log.txt and advances audit_serial (R11.1-R11.3)
// parameters: audit_serial by ref, username, action, details | returns: void
void logaction(int &audit_serial, string username, string action, string details)
{
    audit_serial++;
    ofstream log_file("audit_log.txt", ios::app);
    if (!log_file)
    {
        cout << "Warning: could not write to audit_log.txt!" << endl;
        return;
    }
    log_file << formatserial(audit_serial) << " | " << username << " | " << action << " | " << details << endl;
    log_file.close();
}

// saves a stock change into the 5-slot undo arrays, dropping the oldest if full (R11.4)
// parameters: undo parallel arrays, undo_count by ref, change details | returns: void
void pushundo(string *undo_types, string *undo_codes, int *undo_vials, int *undo_days, int *undo_pos, int &undo_count, string type, string code, int old_vials, int old_day, int old_pos)
{
    if (undo_count == max_undo)
    {
        for (int i = 0; i < max_undo - 1; i++)
        {
            undo_types[i] = undo_types[i + 1];
            undo_codes[i] = undo_codes[i + 1];
            undo_vials[i] = undo_vials[i + 1];
            undo_days[i] = undo_days[i + 1];
            undo_pos[i] = undo_pos[i + 1];
        }
        undo_count = max_undo - 1;
    }
    undo_types[undo_count] = type;
    undo_codes[undo_count] = code;
    undo_vials[undo_count] = old_vials;
    undo_days[undo_count] = old_day;
    undo_pos[undo_count] = old_pos;
    undo_count++;
}

// inserts a batch into the dynamic inventory arrays at old_pos, growing arrays by 1
// parameters: inventory pointers, batch_count by ref, code, vials, day, old_pos | returns: void
void insertbatchat(string *&codes, int *&vials, int *&recv_days, int &batch_count, string code, int old_vials, int old_day, int old_pos)
{
    if (old_pos < 0 || old_pos > batch_count)
        old_pos = batch_count;
    string *new_codes = new string[batch_count + 1];
    int *new_vials = new int[batch_count + 1];
    int *new_days = new int[batch_count + 1];
    for (int i = 0; i < old_pos; i++)
    {
        new_codes[i] = codes[i]; new_vials[i] = vials[i]; new_days[i] = recv_days[i];
    }
    new_codes[old_pos] = code;
    new_vials[old_pos] = old_vials;
    new_days[old_pos] = old_day;
    for (int i = old_pos; i < batch_count; i++)
    {
        new_codes[i + 1] = codes[i]; new_vials[i + 1] = vials[i]; new_days[i + 1] = recv_days[i];
    }
    delete[] codes;
    delete[] vials;
    delete[] recv_days;
    codes = new_codes;
    vials = new_vials;
    recv_days = new_days;
    batch_count++;
}

// reverses the newest stock change, saves inventory.txt, and logs UNDO (R11.4)
// parameters: inventory pointers, batch_count, undo arrays, undo_count, audit_serial, logged_user | returns: void
void undostockchange(string *&codes, int *&vials, int *&recv_days, int &batch_count, string *undo_types, string *undo_codes, int *undo_vials, int *undo_days, int *undo_pos, int &undo_count, int &audit_serial, string logged_user)
{
    if (undo_count == 0)
    {
        cout << "Nothing to undo." << endl;
        return;
    }
    int top = undo_count - 1;
    string type = undo_types[top], code = undo_codes[top];
    int old_vials = undo_vials[top], old_day = undo_days[top], old_pos = undo_pos[top];
    undo_count--;

    if (type == "ADD")
    {
        for (int i = 0; i < batch_count; i++)
        {
            if (codes[i] == code)
            {
                for (int j = i; j < batch_count - 1; j++)
                {
                    codes[j] = codes[j + 1]; vials[j] = vials[j + 1]; recv_days[j] = recv_days[j + 1];
                }
                batch_count--;
                break;
            }
        }
    }
    else if (type == "EDIT" || type == "MERGE")
    {
        for (int i = 0; i < batch_count; i++)
        {
            if (codes[i] == code)
            {
                vials[i] = old_vials;
                recv_days[i] = old_day;
                break;
            }
        }
    }
    else if (type == "DELETE")
        insertbatchat(codes, vials, recv_days, batch_count, code, old_vials, old_day, old_pos);

    if (!saveinventory(codes, vials, recv_days, batch_count))
        return;
    logaction(audit_serial, logged_user, "UNDO", "Reversed " + type + " on " + code);
    cout << "Undo successful: reversed " << type << " on " << code << " and saved inventory.txt." << endl;
}

// displays the last 15 lines of audit_log.txt, oldest at the top (R11.5, Admin only)
// parameters: none | returns: void
void viewauditlog()
{
    ifstream log_file("audit_log.txt");
    if (!log_file)
    {
        cout << "Audit log is empty or not found." << endl;
        return;
    }
    string recent[max_log_view];
    string line;
    int total_lines = 0;
    while (getline(log_file, line))
    {
        while (!line.empty() && (line[line.length() - 1] == '\r' || isspace(line[line.length() - 1])))
            line.erase(line.length() - 1);
        if (!line.empty())
        {
            recent[total_lines % max_log_view] = line;
            total_lines++;
        }
    }
    log_file.close();
    if (total_lines == 0)
    {
        cout << "Audit log is empty." << endl;
        return;
    }
    int show_count = (total_lines < max_log_view) ? total_lines : max_log_view;
    int start_pos = (total_lines < max_log_view) ? 0 : (total_lines % max_log_view);
    cout << endl << "--- Audit Log (Last " << show_count << " Entries, Oldest First) ---" << endl;
    for (int i = 0; i < show_count; i++)
        cout << recent[(start_pos + i) % max_log_view] << endl;
}

// module 12 functions

// computes each BHU's total vials needed, vials given, fill rate, and index pointer array
// parameters: demand_vials, alloc_given, bhu_ids, bhu_ptrs, bhu_needed, bhu_given, fill_rates | returns: void
void fillbhustats(int demand_vials[][num_vaccines], int alloc_given[][num_vaccines], int *bhu_ids, int **bhu_ptrs, int *bhu_needed, int *bhu_given, double *fill_rates)
{
    for (int b = 0; b < num_bhus; b++)
    {
        bhu_ids[b] = b;
        bhu_ptrs[b] = &bhu_ids[b];
        bhu_needed[b] = 0;
        bhu_given[b] = 0;
        for (int v = 0; v < num_vaccines; v++)
        {
            bhu_needed[b] = bhu_needed[b] + demand_vials[b][v];
            bhu_given[b] = bhu_given[b] + alloc_given[b][v];
        }
        fill_rates[b] = (bhu_needed[b] > 0) ? ((bhu_given[b] * fill_rate_scale) / bhu_needed[b]) : 0.0;
    }
}

// sorts an array of BHU index pointers by fill rate descending, then priority score descending (R12.4, R12.7)
// parameters: bhu_ptrs pointer array, fill_rates array, bhu_scores array | returns: void
void rankbhus(int **bhu_ptrs, double *fill_rates, int *bhu_scores)
{
    for (int i = 0; i < num_bhus - 1; i++)
    {
        int best = i;
        for (int j = i + 1; j < num_bhus; j++)
        {
            int cur_b = *bhu_ptrs[j];
            int best_b = *bhu_ptrs[best];
            bool tied = (fabs(fill_rates[cur_b] - fill_rates[best_b]) < round_eps);
            bool better = false;
            if (!tied && fill_rates[cur_b] > fill_rates[best_b])
                better = true;
            else if (tied && bhu_scores[cur_b] > bhu_scores[best_b])
                better = true;
            else if (tied && bhu_scores[cur_b] == bhu_scores[best_b] && cur_b < best_b)
                better = true;
            if (better)
                best = j;
        }
        int *temp = bhu_ptrs[i];
        bhu_ptrs[i] = bhu_ptrs[best];
        bhu_ptrs[best] = temp;
    }
}

// sorts an array of batch index pointers by doses held descending without changing original arrays (R12.6, R12.7)
// parameters: batch_ptrs pointer array, batch_doses array, batch_count | returns: void
void rankbatches(int **batch_ptrs, int *batch_doses, int batch_count)
{
    for (int i = 0; i < batch_count - 1; i++)
    {
        int best = i;
        for (int j = i + 1; j < batch_count; j++)
        {
            int cur_idx = *batch_ptrs[j];
            int best_idx = *batch_ptrs[best];
            if (batch_doses[cur_idx] > batch_doses[best_idx] ||
                (batch_doses[cur_idx] == batch_doses[best_idx] && cur_idx < best_idx))
                best = j;
        }
        int *temp = batch_ptrs[i];
        batch_ptrs[i] = batch_ptrs[best];
        batch_ptrs[best] = temp;
    }
}

// writes report Parts 1, 2, and 3 (vaccine stock summary, fridge statuses, BHU fill-rate ranking) (R12.2-R12.4)
// parameters: output stream, month, vaccine totals, fridge_statuses, BHU data and sorted bhu_ptrs | returns: void
void printreportparts123(ostream &out, int current_month, int *usable_vials, int *reserved_vials, int *quarantined_vials, string *fridge_statuses, string *bhu_names, int *bhu_scores, int *bhu_needed, int *bhu_given, double *fill_rates, int **bhu_ptrs)
{
    out << "=== Monthly Depot Report (Month " << current_month << ") ===" << endl << endl;
    out << "Part 1: Vaccine Stock Summary (Vials and Doses)" << endl;
    out << left << setw(21) << "Vaccine" << setw(15) << "Usable(v/d)"
        << setw(16) << "Reserved(v/d)" << "Quarantined(v/d)" << endl;
    out << string(70, '-') << endl;
    for (int v = 0; v < num_vaccines; v++)
    {
        string u_str = inttostring(usable_vials[v]) + " (" + inttostring(usable_vials[v] * doses_per_vial[v]) + ")";
        string r_str = inttostring(reserved_vials[v]) + " (" + inttostring(reserved_vials[v] * doses_per_vial[v]) + ")";
        string q_str = inttostring(quarantined_vials[v]) + " (" + inttostring(quarantined_vials[v] * doses_per_vial[v]) + ")";
        out << left << setw(21) << vaccine_names[v] << setw(15) << u_str
            << setw(16) << r_str << q_str << endl;
    }

    out << endl << "Part 2: Cold Room Fridge Statuses" << endl;
    out << string(36, '-') << endl;
    for (int f = 1; f <= num_fridges; f++)
        out << "  Fridge " << f << ": " << getfridgestatus(f, fridge_statuses) << endl;

    out << endl << "Part 3: BHUs Ranked by Fill Rate" << endl;
    out << left << setw(6) << "Rank" << setw(12) << "BHU" << setw(10) << "Score"
        << setw(10) << "Given" << setw(10) << "Needed" << "Fill Rate" << endl;
    out << string(60, '-') << endl;
    out << fixed << setprecision(2);
    for (int i = 0; i < num_bhus; i++)
    {
        int b = *bhu_ptrs[i];
        out << left << setw(6) << (i + 1) << setw(12) << bhu_names[b]
            << setw(10) << bhu_scores[b] << setw(10) << bhu_given[b]
            << setw(10) << bhu_needed[b] << (fill_rates[b] + round_eps) << "%" << endl;
    }
}

// writes report Parts 4 and 5 (total km driven and batches ranked by doses held) (R12.5, R12.6)
// parameters: output stream, total_km_driven, codes, vials, batch_doses, sorted batch_ptrs, batch_count | returns: void
void printreportparts45(ostream &out, int total_km_driven, string *codes, int *vials, int *batch_doses, int **batch_ptrs, int batch_count)
{
    out << endl << "Part 4: Delivery Distance" << endl;
    out << string(36, '-') << endl;
    out << "  Total km driven: " << total_km_driven << " km" << endl;

    out << endl << "Part 5: Batches Ranked by Doses Held" << endl;
    out << left << setw(6) << "Rank" << setw(20) << "Batch Code" << setw(21) << "Vaccine"
        << setw(10) << "Vials" << "Doses" << endl;
    out << string(66, '-') << endl;
    string supplier;
    int vaccine_num = 0, expiry_yymm = 0, fridge_num = 0;
    char check_letter = ' ';
    for (int i = 0; i < batch_count; i++)
    {
        int idx = *batch_ptrs[i];
        string temp_code = codes[idx];
        batchdecoder(temp_code, &supplier, &vaccine_num, &expiry_yymm, &fridge_num, &check_letter);
        out << left << setw(6) << (i + 1) << setw(20) << codes[idx]
            << setw(21) << vaccine_names[vaccine_num - 1]
            << setw(10) << vials[idx] << batch_doses[idx] << endl;
    }
}

// builds the 5-part monthly report using pointer-sorted rankings, prints it, writes report_YYMM.txt, and logs REPORT (R12.1-R12.7)
// parameters: inventory, temps, BHU/demand, allocation, total_km_driven, audit_serial, logged_user | returns: void
void generatereport(string *&codes, int *&vials, int *&recv_days, int &batch_count, int current_month, double temps[][readings_per_day], bool repaired[][readings_per_day], int *failed_counts, string *fridge_statuses, bool &temps_loaded, string *bhu_names, int *bhu_pops, int *bhu_days, int *bhu_scores, int *serving_order, int demand_doses[][num_vaccines], int demand_vials[][num_vaccines], bool &bhus_loaded, int *alloc_reserve, int alloc_given[][num_vaccines], bool alloc_done, int total_km_driven, int &audit_serial, string logged_user)
{
    if ((codes == NULL && !loadinventory(codes, vials, recv_days, batch_count)) ||
        (!temps_loaded && !loadandrepairtemps(temps, repaired, failed_counts, fridge_statuses, temps_loaded)) ||
        (!bhus_loaded && !loadbhuanddemand(bhu_names, bhu_pops, bhu_days, bhu_scores, serving_order, demand_doses, demand_vials, bhus_loaded)))
        return;

    int usable_vials[num_vaccines], quarantined_vials[num_vaccines], reserved_vials[num_vaccines];
    computehealthsummary(codes, vials, batch_count, current_month, fridge_statuses, usable_vials, quarantined_vials);
    for (int v = 0; v < num_vaccines; v++)
        reserved_vials[v] = alloc_done ? alloc_reserve[v] : ((usable_vials[v] * reserve_percent) / percent_base);

    int bhu_ids[num_bhus], *bhu_ptrs[num_bhus], bhu_needed[num_bhus], bhu_given[num_bhus];
    double fill_rates[num_bhus];
    fillbhustats(demand_vials, alloc_given, bhu_ids, bhu_ptrs, bhu_needed, bhu_given, fill_rates);
    rankbhus(bhu_ptrs, fill_rates, bhu_scores);

    int alloc_size = (batch_count > 0) ? batch_count : 1;
    int *batch_ids = new int[alloc_size], **batch_ptrs = new int *[alloc_size], *batch_doses = new int[alloc_size];
    string supplier;
    int vaccine_num = 0, expiry_yymm = 0, fridge_num = 0;
    char check_letter = ' ';
    for (int i = 0; i < batch_count; i++)
    {
        batch_ids[i] = i;
        batch_ptrs[i] = &batch_ids[i];
        string temp_code = codes[i];
        batchdecoder(temp_code, &supplier, &vaccine_num, &expiry_yymm, &fridge_num, &check_letter);
        batch_doses[i] = vials[i] * doses_per_vial[vaccine_num - 1];
    }
    rankbatches(batch_ptrs, batch_doses, batch_count);

    string filename = "report_" + inttostring(current_month) + ".txt";
    ofstream report_file(filename.c_str());
    if (report_file)
    {
        printreportparts123(report_file, current_month, usable_vials, reserved_vials, quarantined_vials, fridge_statuses, bhu_names, bhu_scores, bhu_needed, bhu_given, fill_rates, bhu_ptrs);
        printreportparts45(report_file, total_km_driven, codes, vials, batch_doses, batch_ptrs, batch_count);
        report_file.close();
        cout << endl;
        printreportparts123(cout, current_month, usable_vials, reserved_vials, quarantined_vials, fridge_statuses, bhu_names, bhu_scores, bhu_needed, bhu_given, fill_rates, bhu_ptrs);
        printreportparts45(cout, total_km_driven, codes, vials, batch_doses, batch_ptrs, batch_count);
        logaction(audit_serial, logged_user, "REPORT", "Generated " + filename);
        cout << endl << "Monthly report saved to " << filename << "." << endl;
    }
    else
        cout << "Error: could not write " << filename << "!" << endl;

    delete[] batch_ids;
    delete[] batch_ptrs;
    delete[] batch_doses;
}
