#include "movie_comedy.h"

int MovieComedy::calculate_late_fees(int num_of_days_past_due) {
   // I followed the logic of the test cases and saw how to calculate the late fee for each circumstance
   if (num_of_days_past_due == 0) {
      return 0;
   } else if (num_of_days_past_due <= 5) {
      return late_fee_per_day;
   } else if (num_of_days_past_due <= 10) {
      return late_fee_per_day * 2;
   } else {
      return late_fee_per_day * num_of_days_past_due;
   }
}
