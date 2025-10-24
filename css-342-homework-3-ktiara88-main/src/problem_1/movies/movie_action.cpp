#include "movie_action.h"

int MovieAction::calculate_late_fees(int num_of_days_past_due) { //hw
    if (mercy_rule_apply()) { // if the mercy rule applies, then there are no late fees
        return 0;
    }

    // for action movies, the test cases state that the fee is the number of days past the due date
    // times the late fee per day if the mercy rule doesn't apply
    int fee = num_of_days_past_due * late_fee_per_day;

    // however, if the number of days past the due date is at least 5, then the fee gets doubled
    if (num_of_days_past_due >= 5) {
        fee *= 2;
    }
    return fee; // return the fee after making calculations
}

bool MovieAction::action_movie_mercy_rule_apply() {
    return title.find("pulp fiction") != std::string::npos;
}

bool MovieAction::mercy_rule_apply() {
    return StoreMediaInterface::mercy_rule_apply() && action_movie_mercy_rule_apply();
}