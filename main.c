/*CPS 188 - Term Project: Climate-Data-Analysis*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DATA_FILE "GlobalTemperatures.csv"
#define NUM_MONTHS 12
#define YEARS 116  // 2015-1900+1 = 116
#define MAX_LINE_LENGTH 100
#define MAX 100
#define MAX_LINE_LENGTH8 200
#define MAX_LINE_LENGTH9 1024
#define MAX_LINE_LENGTH11 200
#define NUM_CENTURIES9 3

// Function that calculates the century based on the year range
int century_range(int year) {
  if (year >= 1760 && year < 1800) {
    return 18;
  } else if (year >= 1800 && year < 1900) {
    return 19;
  } else if (year >= 1900 && year < 2000) {
    return 20;
  } else if (year >= 2000 && year <= 2015) {
    return 21;
  } else {
    return -1; // Invalid year
  }
}
void question1 ()
{
      FILE *file = fopen(DATA_FILE, "r");
      if (file == NULL) {
          fprintf(stderr, "Error opening file %s\n", DATA_FILE);
          return 1;
      }

      // Skip the header line
      char buffer[1024];
      fgets(buffer, sizeof(buffer), file);

      // Initialize variables to store yearly totals and counts
      int year = 1750;
      double yearly_total = 0.0;
      int num_years = 0;

      // Iterate through each line in the file
      while (fgets(buffer, sizeof(buffer), file) != NULL) {
          // Extract year and temperature from the line
          char *token = strtok(buffer, ",");
          int data_year = atoi(token);
          token = strtok(NULL, ",");
          double temperature = atof(token);

          // Check if the current year matches the year we're calculating for
           if(data_year >= 1760){

          if (data_year == year) {
              yearly_total += temperature;
          } else {
              // Calculate the yearly average and print it
             if(year >= 1760){
              double yearly_average = yearly_total / NUM_MONTHS;
              printf("Year %d: %.2f\n", year, yearly_average);
              }
              // Reset variables for the next year
              year = data_year;
              yearly_total = temperature;
              num_years++;
          }
     }}

    // Calculate and print the average for 2015
    double last_year_average = yearly_total / NUM_MONTHS;
    printf("Year %d: %.2f\n", year, last_year_average);

    // Print the number of years processed
    printf("Total years processed: %d\n", num_years);

      fclose(file);
      return 0;
  }

void question2 ()
{
      char buffer2[1024];  // skip the header line
      double temp[4] = {0};  // store's the sum of temperatures per century, has to be double
      int count[4] = {0}; // store's the count of temperatures per century

      // Open the file for reading, if it fails, returns an error message
      FILE *data = fopen(DATA_FILE, "r");
      if (data == NULL) {
        fprintf(stderr,"There is an error in opening the file. Please check the file name and try again.%s\n", 
                DATA_FILE);
        return 1;
      }

      // Skip the header line, read the file and store it in the character array buffer 
      fgets(buffer2, sizeof(buffer2), data);

      // Read the file line by line, and extract the data ex: year, temp
      // strtok, atoi, atof comes from the libraries
      while (fgets(buffer2, sizeof(buffer2), data) != NULL) {
        char *token2 = strtok(buffer2, ",");
        int year2 = atoi(token2);
        token2 = strtok(NULL, ",");
        double land_temps = atof(token2);

        //Find the century of the current year from the century range function
        int century = century_range(year2);

        /* If the century is not -1, then add the temperature to the corresponding century's sum and increment the */
        // count (will update the century's sum and count)
        if (century != -1) {
          temp[century - 18] += land_temps;
          count[century - 18]++;
        }
      }
      //Print the average land temperature for each century 
      printf("The average land temperature for each century:\n\n");

      /* for loop that calculates and prints the average land temperature for each century in the range of 1760-2015*/
      for (int i = 0; i <= 3; i++) {
        double average_temp = ((double)temp[i]) / (count[i]);
        printf("Average of century %d: %0.2f\n", i + 18, average_temp);
      }
      // Close the file
      fclose(data);
  return 0;
    }

void question3 ()
{
      // Declare Variable types and initialize 
      int year3, month;
      float temp3, averages[12] = {0.0};
      char line[1024];

      // Open CSV file 
      FILE *data;
      data = fopen("GlobalTemperatures.csv", "r");
      if (data == NULL) {
          printf("Error opening file!\n");
          return 1;
      }

      // Skip Header line
      fgets(line, sizeof(line), data);

      //Read data from file, Decrement month to start from january
      while (fgets(line, sizeof(line), data)) {
          sscanf(line, "%d-%d%*[^,],%f", &year3, &month, &temp3);
          if (year3 >= 1900 && year3 <= 2015) {
              averages[month - 1] += temp3;
          }
      }

      // Calculate average for each month
      for (int i = 0; i < 12; i++) {
          averages[i] = averages[i] / YEARS;
          printf("The average temperature for Month %d is: %.2f\n", i+1, averages[i]);
      }

      fclose(data);
      return 0;
  }

void question4 ()
{
  FILE *data = fopen("GlobalTemperatures.csv", "r");
  if (data == NULL) {
      printf("Error opening file.\n");
      return 1;
  }

  char line4[MAX_LINE_LENGTH];
  float hottestTemp = -9999.0, coldestTemp = 9999.0;
  char hottestDate[20], coldestDate[20], date[20];
  float avgTemp;

  // Skip the header line
  fgets(line4, MAX_LINE_LENGTH, data);

  while (fgets(line4, MAX_LINE_LENGTH, data) != NULL) {
      // Extract date and LandAverageTemperature
      sscanf(line4, "%[^,],%f", date, &avgTemp);

      // Check if avgTemp is valid (not missing)
      if (avgTemp > hottestTemp) {
          hottestTemp = avgTemp;
          strcpy(hottestDate, date);
      }

      if (avgTemp < coldestTemp) {
          coldestTemp = avgTemp;
          strcpy(coldestDate, date);
      }
  }

  printf("Hottest Month: %s with an average temperature of %.2f\n", hottestDate, hottestTemp);
  printf("Coldest Month: %s with an average temperature of %.2f\n", coldestDate, coldestTemp);

  fclose(data);

  return 0;
  }

void question5 ()
{

      FILE *data = fopen(DATA_FILE, "r");
      if (data == NULL) {
          fprintf(stderr, "Error opening file %s\n", DATA_FILE);
          return 1;
      }

      // Skip the header line
      char buffer5[1024];
      fgets(buffer5, sizeof(buffer5), data);

      // Initialize variables to store yearly totals and counts
      int year5 = 1750;
      double yearly_total5 = 0.0;
      int num_years5 = 0;
      int min_year = 1750;
      int max_year = 1750;
      double cold = 8;
      double hot = 8;

      FILE *outputFile = fopen("plot.data", "w");
          if (outputFile == NULL) {
              fprintf(stderr, "Error creating plot file.\n");
              return 1;
          }
      // Iterate through each line in the file
      while (fgets(buffer5, sizeof(buffer5), data) != NULL) {
          // Extract year and temperature from the line
          char *token5 = strtok(buffer5, ",");
          int data_year = atoi(token5);
          token5 = strtok(NULL, ",");
          double temperature5 = atof(token5);

          // Check if the current year matches the year we're calculating for
           if(data_year >= 1760){

          if (data_year == year5) {
              yearly_total5 += temperature5;
          } else {
              // Calculate the yearly average 
             if(year5 >= 1760){
              double yearly_average5 = yearly_total5 / NUM_MONTHS;
              if(yearly_average5 < cold){
                min_year = year5;
                cold = yearly_average5;
              }
              else if(yearly_average5 > hot){
                max_year = year5;
                hot = yearly_average5;
              }
              }
              // Reset variables for the next year
              year5 = data_year;
              yearly_total5 = temperature5;
              num_years5++;
          }
     }}
    // Calculate the average for the last year
    double last_year_average5 = yearly_total5 / NUM_MONTHS;

    if(last_year_average5 < cold){
      min_year = year5;
      cold = last_year_average5;
    }
    else if(last_year_average5 > hot){
      max_year = year5;
      hot = last_year_average5;
    }

    //Print Hottest and Coldest year
      printf("Hottest Year: %.2lf degrees in %d.\n", hot, max_year);
      printf("Coldest Year: %.2lf degrees in %d.\n", cold, min_year);

      fclose(data);
      return 0;
  }

void question6 ()
{
  FILE *data = fopen(DATA_FILE, "r");
      if (data == NULL) {
          fprintf(stderr, "Error opening file %s\n", DATA_FILE);
          return 1;
      }

      // Skip the header line
      char buffer6[1024];
      fgets(buffer6, sizeof(buffer6), data);

      // Initialize variables to store yearly totals and counts
      int year6 = 1750;
      double yearly_total6 = 0.0;
      int num_years6 = 0;
      int min_year6 = 1750;
      int max_year6 = 1750;
      double cold6 = 8;
      double hot6 = 8;

      FILE *outputFile6 = fopen("plot6.data", "w");
          if (outputFile6 == NULL) {
              fprintf(stderr, "Error creating plot file.\n");
              return 1;
          }
      // Iterate through each line in the file
      while (fgets(buffer6, sizeof(buffer6), data) != NULL) {
          // Extract year and temperature from the line
          char *token6 = strtok(buffer6, ",");
          int data_year6 = atoi(token6);
          token6 = strtok(NULL, ",");
          double temperature6 = atof(token6);

          // Check if the current year matches the year we're calculating for
           if(data_year6 >= 1760){

          if (data_year6 == year6) {
              yearly_total6 += temperature6;
          } else {
              // Calculate the yearly average and print it
             if(year6 >= 1760){
              double yearly_average6 = yearly_total6 / NUM_MONTHS;
              fprintf(outputFile6," %d %.2f\n", year6, yearly_average6);
              }
              // Reset variables for the next year
              year6 = data_year6;
              yearly_total6 = temperature6;
              num_years6++;
          }
     }}
    // Calculate and print the average for the last year
    double last_year_average6 = yearly_total6 / NUM_MONTHS;
    fprintf(outputFile6, " %d %.2f\n", year6, last_year_average6);

    printf("Plot data generated successfully.\n");

      fclose(data);
      return 0;
  }

void question7 ()
{
  // Declare Variables and Data Types
    double temp7, avg19[MAX], avg20[MAX], temp19[MAX] = {0}, temp20[MAX] = {0};
    int i7, year7, count19[MAX] = {0}, count20[MAX] = {0};      
    char line7[1024], date7[20];
    FILE *in = fopen("GlobalTemperatures.csv", "r");
    FILE *out = fopen("plot7.data", "w");

    // Skip header row 
    fgets(line7, sizeof(line7), in);

    while (fgets(line7, sizeof(line7), in)) {
      sscanf(line7, "%[^,],%lf", date7, &temp7);
      sscanf(date7, "%d-%*d-%*d", &year7);  // Extract yearly data

      if (year7 >= 1800 && year7 <= 1899) {
          temp19[year7 % 100] += temp7;
          count19[year7 % 100]++;  
        } else if (year7 >= 1900 && year7 <= 1999) {
          temp20[year7 % 100] += temp7;
          count20[year7 % 100]++;
        }
      }

    // Calculate average for 19th century
    for (i7= 0; i7 < MAX; i7++) {
      if (count19[i7] > 0) {
        avg19[i7] = temp19[i7] / (double)count19[i7];
      } else {
        avg19[i7] = 0;
      }
    }

    // Calculate average for 20th century
    for (i7 = 0; i7 < MAX; i7++) {
      if (count20[i7] > 0) {
        avg20[i7] = temp20[i7] / count20[i7];
      } else {
        avg20[i7] = 0;
      }
    }

    // Print data with last 2 digits of year and average temperatures
    for (i7 = 0; i7 < MAX; i7++) {
      fprintf(out, "%3d     %.2lf     %.2lf\n", i7+1, avg19[i7], avg20[i7]);
    }

    
    fclose(in);
    fclose(out);
  printf("Plot data generated successfully.\n");
    return 0;
  }

void question8 ()
{
      // Open the input and output files
      FILE *input_file = fopen("GlobalTemperatures.csv", "r");
      FILE *output_file = fopen("plot8.data", "w");
      if (input_file == NULL || output_file == NULL) {
          printf("Error opening file.\n");
          return 1;
      }

      char line8[MAX_LINE_LENGTH8];
      int current_year8 = 0;
      int previous_year8 = 0;
      float total_avg_temp8 = 0.0;
      float total_max_temp8 = 0.0; // Total of max temperatures for the year
      float total_min_temp8 = 0.0; // Total of min temperatures for the year
      int record_count8 = 0;

      // Write the header to the output file
      fprintf(output_file, "#Year LandAvgTempAvg LandMaxTempAvg LandMinTempAvg\n");

      // Skip the first line of the input file (header)
      fgets(line8, MAX_LINE_LENGTH8, input_file);

      // Process each line of the input file
      while (fgets(line8, MAX_LINE_LENGTH8, input_file) != NULL) {
          // Get the year from the line
          sscanf(line8, "%4d", &current_year8); 

          // Ignore years before 1850
          if (current_year8 < 1850) continue;

          // If it's a new year, write out the totals from the previous year
          if (current_year8 != previous_year8 && previous_year8 != 0) {
              float average_temp8 = total_avg_temp8 / record_count8;
              float average_max_temp8 = total_max_temp8 / record_count8; // Corrected calculation
              float average_min_temp8 = total_min_temp8 / record_count8; // Corrected calculation

              fprintf(output_file, "%d %.2f %.2f %.2f\n", previous_year8, average_temp8, average_max_temp8, average_min_temp8);

              // Reset the totals for the new year
              total_avg_temp8 = 0.0;
              total_max_temp8 = 0.0; 
              total_min_temp8 = 0.0; 
              record_count8 = 0;
          }

          // Extract temperature data 
          float avg_temp8, max_temp8, min_temp8;
          if (sscanf(line8, "%*[^,],%f,%*[^,],%f,%*[^,],%f", &avg_temp8, &max_temp8, &min_temp8) >= 1) {
              total_avg_temp8 += avg_temp8;
              total_max_temp8 += max_temp8; 
              total_min_temp8 += min_temp8; 
              record_count8++;
          }

          previous_year8 = current_year8;

          // Stop the loop 
          if (current_year8 == 2016) break;
      }

      // Write out the totals for the last year 
      if (record_count8 > 0) {
          float average_temp8 = total_avg_temp8 / record_count8;
          float average_max_temp8 = total_max_temp8 / record_count8; 
          float average_min_temp8 = total_min_temp8 / record_count8; 

          fprintf(output_file, "%d %.2f %.2f %.2f\n", previous_year8, average_temp8, average_max_temp8, average_min_temp8);
      }

      fclose(input_file);
      fclose(output_file);

  printf("Plot data generated successfully.\n");

      return 0;
  }


        void processTemperature(double a, double l, double h, double *average, double *low, double *high) {
            *average += a;
            *low += l;
            *high += h;

        }

        int getCenturyIndex9(int year9) {
             if (year9 >= 1850 && year9 <= 1899)
                return 0; // 19th century
            else if (year9 >= 1900 && year9 <= 1999)
                return 1; // 20th century
            else if (year9 >= 2000 && year9 <= 2015)
                return 2; // 21st century
            else
                return -1;
        }
  void question9 ()
{
  //declare variables and data type
  double averageTemperatures9[NUM_CENTURIES9] = {0};
  double lowTemperatures9[NUM_CENTURIES9] = {0};
  double highTemperatures9[NUM_CENTURIES9] = {0};
  int YEARS_PER_CENTURY9[NUM_CENTURIES9] = {50,100,16};

      FILE *data = fopen("GlobalTemperatures.csv", "r");
      if (data == NULL) {
          fprintf(stderr, "Error opening file.\n");
          return 1;
      }

      char line9[MAX_LINE_LENGTH9];
      fgets(line9, MAX_LINE_LENGTH9, data); // skip header

      while (fgets(line9, MAX_LINE_LENGTH9, data)) {
          int year9;
          double landAvgTemp9, landMaxTemp9, landMinTemp9;
          sscanf(line9, "%d-%*d-%*d,%lf,%*f,%lf,%*f,%lf,%*f", &year9, &landAvgTemp9, &landMaxTemp9, &landMinTemp9);

          int centuryIndex9 = getCenturyIndex9(year9);
          if (centuryIndex9 != -1) {
              processTemperature(landAvgTemp9, landMaxTemp9, landMinTemp9, &averageTemperatures9[centuryIndex9], &lowTemperatures9[centuryIndex9], &highTemperatures9[centuryIndex9]);
          }
      }

      fclose(data);

      FILE *outputFile = fopen("plot9.data", "w");
      if (outputFile == NULL) {
          fprintf(stderr, "Error creating plot file.\n");
          return 1;
      }

      for (int i9 = 0; i9 < NUM_CENTURIES9; i9++) {

          fprintf(outputFile, "%d %.2f %.2f %.2f\n",(19+i9), averageTemperatures9[i9] / (YEARS_PER_CENTURY9[i9]*12), lowTemperatures9[i9] / (YEARS_PER_CENTURY9[i9]*12), highTemperatures9[i9] / (YEARS_PER_CENTURY9[i9]*12));
      }
   printf("Plot data generated successfully.\n");
      return 0;
  }


void question10 ()
{

    // Declare variable types
    int year10, month10, day10;
    float temperature10, uncertainty, average_temperature10[12] = {0.0}, average10[12] = {0.0};
    int count10[12] = {0};
    char line10[1024];

    // Open the CSV file for reading
    FILE *inq10 = fopen("GlobalTemperatures.csv", "r");
    FILE *outq10 = fopen("plot10.data", "w");

    // Check if file opened successfully
    if (inq10 == NULL) {
      printf("Error opening file!\n");
      return 1;
    }

    // Skip the header line
    fgets(line10, sizeof(line10), inq10);

    // Read data from the file
    while (fgets(line10, sizeof(line10), inq10)) {
      if (sscanf(line10, "%d-%d-%d,%f,%f", &year10, &month10, &day10, &temperature10, &uncertainty) == 5) {
        if (year10 >= 2000 && year10 <= 2015) {
          average_temperature10[month10 - 1] += temperature10;
          average10[month10 - 1] += uncertainty;
          count10[month10 - 1]++;
        }
      }
    }

    // Close the CSV file
    fclose(inq10);

    // Print the calculated values for each month
    for (int i10 = 0; i10 < 12; i10++) {
      if (count10[i10] > 0) {
        // Calculate average temperature and uncertainty
        average_temperature10[i10] /= count10[i10];
        average10[i10] /= count10[i10];
        fprintf(outq10,"%2d    %7.3f    %7.3f\n", i10 + 1, average_temperature10[i10], average10[i10]);
      } 
      }
  printf("Plot data generated successfully.\n");
    return 0;
  }

void question11 ()
{
   // Open the input and output files
      FILE *input_file = fopen("GlobalTemperatures.csv", "r");
      FILE *output_file = fopen("plot11.data", "w");
      if (input_file == NULL || output_file == NULL) {
          printf("Error opening file.\n");
          return 1;
      }

      char line11[MAX_LINE_LENGTH11];
      int current_year11 = 0;
      int previous_year11 = 0;
      float total_land_avg_temp11 = 0.0;
      float total_land_and_ocean_avg_temp11 = 0.0; // Total of land and ocean average temperatures for the year
      int record_count = 0;

      // Write the header to the output file
      fprintf(output_file, "#Year LandAvgTempAvg LandAndOceanAvgTempAvg\n");

      // Skip the first line of the input file (header)
      fgets(line11, MAX_LINE_LENGTH11, input_file);

      // Process each line of the input file
      while (fgets(line11, MAX_LINE_LENGTH11, input_file) != NULL) {
          // Get the year from the line
          sscanf(line11, "%4d", &current_year11); 

          // Ignore years before 1850
          if (current_year11 < 1850) continue;

          // If it's a new year, write out the totals from the previous year
          if (current_year11 != previous_year11 && previous_year11 != 0) {
              float average_land_temp11 = total_land_avg_temp11 / record_count;
              float average_land_and_ocean_temp11 = total_land_and_ocean_avg_temp11 / record_count; // Corrected calculation

              fprintf(output_file, "%d %.2f %.2f\n", previous_year11, average_land_temp11, average_land_and_ocean_temp11);

              // Reset the totals for the new year
              total_land_avg_temp11 = 0.0;
              total_land_and_ocean_avg_temp11 = 0.0;
              record_count = 0;
          }

          // Extract temperature data 
          float avg_temp11, land_and_ocean_avg_temp11;
          // Adjusted to extract LandAverageTemperature and LandAndOceanAverageTemperature
          if (sscanf(line11, "%*[^,],%f,%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%f", &avg_temp11, &land_and_ocean_avg_temp11) == 2) {
              total_land_avg_temp11 += avg_temp11;
              total_land_and_ocean_avg_temp11 += land_and_ocean_avg_temp11; 
              record_count++;
          }

          previous_year11 = current_year11;

          // Stop the loop 
          if (current_year11 == 2016) break;
      }

      // Write out the totals for the last year 
      if (record_count > 0) {
          float average_land_temp11 = total_land_avg_temp11 / record_count;
          float average_land_and_ocean_temp11 = total_land_and_ocean_avg_temp11 / record_count;

          fprintf(output_file, "%d %.2f %.2f\n", previous_year11, average_land_temp11, average_land_and_ocean_temp11);
      }

      fclose(input_file);
      fclose(output_file);

      printf("Plot data generated successfully.\n");

      return 0;
  }

int main() {
   /*Question 1 - Based on the land average temperature column, calculate the yearly averages for each year between 1760 
   and 2015 (the average of the twelve months of each year). One average per year. Ignore the years 1750-1759.*/
  printf("Question 1:\n");
  printf("------------------------------------------------------------\n");
  question1 ();

  /*Question 2 - Based on the land average temperature column, calculate the average land temperature for the different centuries: 18th century (1760-1799), 19th century (1800-1899), 20th century (1900-1999) and 21st century (2000-2015). One average per century.*/
  printf("\nQuestion 2:\n");
  printf("------------------------------------------------------------\n");
  question2 ();

  /*Question 3 - Based on the land average temperature column, calculate the monthly averages for each month for all years combined between 1900 and 2015. A total of twelve averages. One average per month.*/
  printf("\nQuestion 3:\n");
  printf("------------------------------------------------------------\n");
  question3 ();

  /*Question 4 - Based on the land average temperature column, what was the hottest month recorded and what was the coldest month recorded (month and year in each case). In case of a tie, mention only one (doesn't matter which one). */
  printf("\nQuestion 4:\n");
  printf("------------------------------------------------------------\n");
  question4 ();

  /*Question 5 - Based on your answer in question 1, what year was the hottest and what year was the coldest? */
  printf("\nQuestion 5:\n");
  printf("------------------------------------------------------------\n");
  question5 ();

  /*Question 6 - Based on your answer in question 1, generate a GNUPlot data file and use GNUPlot to make a graph (line plot) of the yearly temperatures for the years 1760 to 2015. Label the axes clearly and add a title and legend to your graph. */

  //GnuPlot script:
  /*set title 'Temperature Averages per Year ranging from 1760 - 2015'
    set xlabel 'Years'
    set ylabel 'Average Temps'
    plot 'plot6.data' title 'Temperatures' with l*/

  printf("\nQuestion 6:\n");
  printf("------------------------------------------------------------\n");
  question6 ();

  /*Question 7 - Generate a GNUPlot data file and use GNUPlot to make a graph (line plots) of the average land temperatures for the 19th and 20th centuries. Put both lines on the same figure. Ensure that you have the same x-axis scale (for example 1852 and 1952 would both have an x-value of 52).  Have your two line plots with different colours. Label the axes clearly and add a title and legend to your graph.*/

  //GnuPlot script:
  /*set xrange [0:100]
    set xlabel "Year"
    set ylabel "Avg Temp"
    set title "Avg Land temp for 19th and 20th Century"
    plot 'plot7.data' using 1:2 title "19th Century" with lines linetype 1 lc rgb "red", 'plot7.data' using 1:3 title "20th Century" with lines linetype 2 lc rgb "blue"*/

  printf("\nQuestion 7:\n");
  printf("------------------------------------------------------------\n");
  question7 ();

  /*Question 8 - Using the columns LandAverageTemperature, LandMaxTemperature and LandMinTemperature, generate a GNUPlot data file and use GNUPlot to make line plots that show all three temperatures on the same figure. Use the years for the x-axis (use only the years between 1850 and 2015) and the yearly averages for the y-axis. Use three different colours (or different line styles) for the three lines. Make sure that the line plotting LandAverageTemperature stands out from the other two (ex: make that line thicker). Make sure your graph has a title, axes labels and a legend that explicitly tells which line is which.*/

  //GnuPlot script:
  /*set terminal svg enhanced size 800,600
  set title "Land, Maximum, and Minimum Temperature Average from 1850-2015" font ',20'
  set xlabel "Time in years" font ',18'
  set ylabel "Yearly Averages in degrees celcius" font ',20'
  set xtics font ',20'
  set ytics font ',20'
  set xrange [1850:2015]
  set yrange [-2:16]
  set grid
  plot "question8.txt" using 1:3 with lines linecolor "purple" linewidth 2 title 'LandMaxtemp',\
       "question8.txt" using 1:4 with lines linecolor "orange" linewidth 2 title 'LandMinTemp',\
       "question8.txt" using 1:2 with lines linewidth 4 title 'LandAverageTemp'*/

  printf("\nQuestion 8:\n");
  printf("------------------------------------------------------------\n");
  question8 ();

  /*Question 9 - Using the columns LandAverageTemperature, LandMaxTemperature and LandMinTemperature, generate a GNUPlot data file and use GNUPlot to make 3 bar plots (box or histogram plots) that show the average, low and high temperatures for each of the 19th (after 1850), 20th and 21st centuries. Put all 3 plots on the same figure displayed as subplots (multiplots). Each plot will show the boxes with different colours (one colour per century). Have a title to your figure and have the low or average or high as the title on each subplot. */

  //GnuPlot script:
  /*# Set the style for histogram data
set style data histograms
set style fill solid noborder

# Define line colors for the histograms
set linetype 1 lc rgb 'red'
set linetype 2 lc rgb 'orange'
set linetype 3 lc rgb 'yellow'

# Define the layout for multiplot
set multiplot layout 1,3  title "Land’s Lowest, Average and Highest Temperatures per century" font ",14"

# Set common options for all plots
set boxwidth 0.8
set yrange [0:20]

# Plot for Low
set title 'Low Temperatures'
set ylabel 'Temperature'
set xlabel 'Century'
plot 'plot9.data' using 0:4:($0+1):xtic(1) with boxes lc variable notitle


# Plot for Average
set title 'Average Temperatures'
set ylabel 'Temperature'
set xlabel 'Century'
plot 'plot9.data' using 0:2:($0+1):xtic(1) with boxes lc variable notitle


# Plot for High
set title 'High Temperatures'
set ylabel 'Temperature'
set xlabel 'Century'
plot 'plot9.data' using 0:3:($0+1):xtic(1) with boxes lc variable notitle


# End of multiplot
unset multiplot
    */
  printf("\nQuestion 9:\n");
  printf("------------------------------------------------------------\n");
  question9 ();

  /*Question 10 - For the years 2000 to 2015, generate a GNUPlot data file and use GNUPlot to make an error bar plot of the average land temperature by month. Use the uncertainty column for land temperatures to draw the error bars. */

  //GnuPlot Script:
  /*set style data errorbars
    set xlabel "Month"
    set ylabel "Temperature Uncertainty"
    set title "Temperature Uncertainty by Month from 2000 - 2015"
    plot 'plot10.data' using 1:2:3 title "Uncertainty"*/

  printf("\nQuestion 10:\n");
  printf("------------------------------------------------------------\n");
  question10 ();

  /*Question 11 - Generate a GNUPlot data file and use GNUPlot to do a plot similar to what you did in question 6 (LandAverageTemperature) but only for the years 1850 to 2015 and add the data for the LandAndOceanAverageTemperatures column. Have the two lines on the same figure. Label the axes clearly and add a title and legend to your graph..*/

  //GnuPlot Script:
  /*set title 'Land vs Land and Ocean Temperature Average from 1850-2015' font ",20"
    set ylabel 'Yearly Temperature Averages in Degrees Celcius' font ",20"
    set xlabel 'Time in Years' font ",20"
    set grid
    set xrange [1850:2015]
    set yrange [4:18]

    plot "plot11.data" using 1:2 with lines linecolor "red" title 'LandTempAverage',\
    "plot11.data" using 1:3 with lines linecolor "blue" title 'LandandOceanTempAverage'*/

  printf("\nQuestion 11:\n");
  printf("------------------------------------------------------------\n");
  question11 ();
    return 0;
}
