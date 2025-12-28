#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void print_uptime(double seconds) {
  int days = seconds / 86400;
  int hours = ((int)seconds % 86400) / 3600;
  int mins = ((int)seconds % 3600) / 60;

  printf("System uptime: %d days, %d hours, %d minutes\n",
          days, hours, mins);
}


void print_memory_info(void) {
  FILE *fp;
  char line[256];
  long mem_total = 0, mem_free = 0, mem_available = 0;

  fp = fopen("/proc/meminfo", "r");
  if (fp == NULL) {
  printf("Error: Cannot open /proc/meminfo\n");
  return;
  }
  while (fgets(line, sizeof(line), fp) != NULL) {
    sscanf(line, "MemTotal: %ld kB", &mem_total);
    sscanf(line, "MemFree: %ld kB", &mem_free);
    sscanf(line, "MemAvailable: %ld kB", &mem_available);
  }

  fclose(fp);

  printf("\nMemory:\n");
  printf(" Total:   %ld MB\n", mem_total / 1024);
  printf(" used:  %ld MB\n", (mem_total - mem_available) / 1024);
}

void print_cpu_usage(void) {
  FILE *fp;
  char cpu_label[10];
  long user1, nice1, system1, idle1;
  long user2, nice2, system2, idle2;
  long total1, total2, idle_delta, total_delta;
  double usage;

  // First reading
  fp = fopen("/proc/stat", "r");
  if (fp == NULL) {
    printf("Error: Cannot open /proc/stat|n");
    return;
  }
  fscanf(fp, "%s %ld %ld %ld %ld",
       cpu_label, &user1, &nice1, &system1, &idle1);
  fclose(fp);
  
  total1 = user1 + nice1 + system1 + idle1;
  
  // Sleep for 1 seconds
  sleep(1);

  // Second reading
  fp = fopen("/proc/stat", "r");
  if (fp == NULL) {
    printf("Error: Cannot open /proc/stat|n");
    return;
  }
  fscanf(fp, "%s %ld %ld %ld %ld",
       cpu_label, &user2, &nice2, &system2, &idle2);
  fclose(fp);
  
  total2 = user2 + nice2 + system2 + idle2;
  
  // calculate deltas
  idle_delta = idle2 - idle1;
  total_delta = total2 - total1;

  // Calculate peercentage
  usage = 100.0 * (total_delta - idle_delta) /total_delta;

  printf("\nCPU Usage: %.1f%%\n", usage);
}

void print_load_average(void) {
  FILE *fp;
  double load1, load5, load15;

  fp = fopen("/proc/loadavg", "r");
  if (fp == NULL) {
    printf("Error: Cannot open /pro/loadavg\n");
  }

  fscanf(fp, "%lf %lf %lf", &load1, &load5, &load15);
  fclose(fp);

  printf("\nLoad Average: %.2f, %.2f, %.2f\n", load1, load5, load15);
}

int main(void) {
  FILE *fp;
  double uptime, idle;

  fp = fopen("/proc/uptime", "r");
  if (fp == NULL) {
    printf("Error: Cannot open /proc/uptime\n");
    return 1;
  }

  fscanf(fp, "%lf %lf", &uptime, &idle);
  fclose(fp);

  print_uptime(uptime);
  print_memory_info();
  print_cpu_usage();
  print_load_average();
  return 0;
}
