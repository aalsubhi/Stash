/*
This code written by Arwa Alsubhi.
*/
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <termios.h>

//////////////// header file to get elapsed time for diffrents OS
#if defined(_WIN32)
#include <Windows.h>
#elif defined(__unix__) || defined(__unix) || defined(unix) || (defined(__APPLE__) && defined(__MACH__))
#include <unistd.h>	/* POSIX flags */
#include <time.h>	/* clock_gettime(), time() */
#include <sys/time.h>	/* gethrtime(), gettimeofday() */
#if defined(__MACH__) && defined(__APPLE__)
#include <mach/mach.h>
#include <mach/mach_time.h>
#endif
#else
#error "Unable to define getRealTime( ) for an unknown OS."
#endif
/////////////////////////////////////////////////////////////////



int record_time_sec =0;
char output_file_name[550];
FILE *logData_outf;



unsigned char buf[7];
int port;
int count =0;
double getRealTime(void);

/* Serial init and configuration */
void init_serial(int argc, char **argv) {
	struct termios settings;
	// Open the serial port
	port = open(argv[1], O_RDWR);
	if (port < 0) {
		fprintf(stderr, "Unable to open %s\n", argv[1]);
		exit(0);
	}

	// Configure the port
	tcgetattr(port, &settings);
	cfmakeraw(&settings);
	tcsetattr(port, TCSANOW, &settings);
}


/////////////////////////////



void idle_impl()
{   int n;
		double timestamp = 0.0;
		double elapsed = 0.0 , elapsed_ms, start, end;
		unsigned long timeStampeMillis, timeStampeMicros;
    unsigned char required_logging_Time [4];
		required_logging_Time[0] = record_time_sec;
		required_logging_Time[1] = record_time_sec >> 8;
		required_logging_Time[2] = record_time_sec >> 16;
		required_logging_Time[3] = record_time_sec >> 24;
		n = write(port, required_logging_Time, 4);
 	 if (n>0)
 	 {
 		 printf("sent required logging Time to Teensy %d seconds\n", record_time_sec);

 	 }
	  // usleep ((1 + 25) * 100);             // sleep enough to transmit the 1 plus
 		// 															// receive 25:  approx 100 uS per char transmit

    start = getRealTime( );
   	while (1)
		{

			//printf("waiting for data\n");
			memset(buf, 0, sizeof(unsigned char) * 6);
			n = read(port, buf, 6);
			if (n < 5)
			{
				fprintf(stderr, "error reading from port, read %d\n", n);
				continue;
			}

			//printf("read data\n");
      end = getRealTime( );
			logData_outf = fopen(output_file_name, "a");
			//unsigned int check = ((buf[7] << 8) + buf[6]);
			if (buf[5] == 0xFF) {
				time_t t = time(NULL);
				struct tm tm = *localtime(&t);



       //printf("got some data");
       timestamp =  end - start ;
			//////get data////////////
       //Vcc_ADC = (((buf[1]) << 8) + buf[0]);
			  timeStampeMillis =  (buf[4] << 24) | (buf[3] << 16) |(buf[2] << 8) | buf[1];
		 	//timeStampeMicros = (buf[8] << 24) | (buf[7] << 16) |(buf[6] << 8) | buf[5];



    //elapsed_ms  = elapsed * 1000;
		  printf("%d-%d-%d %d:%d:%d, ", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday, tm.tm_hour, tm.tm_min, tm.tm_sec);
			printf("%lf, %lu,",timestamp, timeStampeMillis);

			//Pipe data to the file
     	fprintf(logData_outf, "%lf,%lu,",timestamp,timeStampeMillis);
			fprintf(logData_outf,"%d-%d-%d %d:%d:%d , ", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday, tm.tm_hour, tm.tm_min, tm.tm_sec);

      for (int i =0; i<8 ; i++)
			{
          int bitStatus = (buf[0] >> i) & 1;
					fprintf(logData_outf, "%d ",bitStatus);
					printf("%d ", bitStatus);
					if (i!=7)
					{
                  fprintf(logData_outf, ",");
                  printf(",");
					}

			}
	 		fprintf(logData_outf, "\n");
	    printf("\n");
      fclose(logData_outf);

			}
			//end = getRealTime( );
      elapsed = end - start ; // in seconds
			//printf("elapsed %lf , record_time_sec %lf\n",elapsed,double(record_time_sec));
			if(elapsed > double(record_time_sec))
			{
			  //printf("elapsed %lf , record_time_sec %lf",elapsed,double(record_time_sec));

				printf("=======\ndone logging Data to %s  for %lf seconds!\n=======\n", output_file_name,elapsed);
		    break;
	   }

  	}//end while


}// end idle_impl

int main ( int argc, char** argv )   // Create Main Function For Bringing It All Together
{

	if (argc < 3) {
		fprintf(stderr, "This program logs data \n");
		fprintf(stderr, "	Usage:   ./logData <port> <log_time_sec> <file_name> \n");
		exit(0);
	}
	 int tempint = atoi(argv[2]);
	if(tempint < 1) {
		fprintf(stderr, "log_time_sec needs to be positive and longer than 1 second\n");
		exit(0);
	}
	record_time_sec = tempint ;
	printf ("time required %d\n", record_time_sec);
	if (argc > 2) {
		strcpy(output_file_name, argv[3]);
		strcat (output_file_name,".txt");

	}
	printf("Saving to %s...\n", output_file_name);

	init_serial(argc, argv);
//  printf("starting\n");
 logData_outf = fopen(output_file_name, "a");
 fprintf(logData_outf,"Received_TimeStamp_in_s,Teesnsy_TimeStamp_in_ms,Received_TimeStamp_in_Date_Format,VCC,Sensor_INT,Radio_INT,Sensor_gate,Radio_gate,None,None,None\n");
	idle_impl();
	close(port);

  return 0;
}


/*
This function returns the real time, in seconds, or -1.0 if an error occurred.
 *
 * Time is measured since an arbitrary and OS-dependent start time.
 * The returned real time is only useful for computing an elapsed time
 * between two calls to this function.
  * Author:  David Robert Nadeau
  * Site:    http://NadeauSoftware.com/
  * License: Creative Commons Attribution 3.0 Unported License
  *     http://creativecommons.org/licenses/by/3.0/deed.en_US
 */
double getRealTime( )
{
#if defined(_WIN32)
	FILETIME tm;
	ULONGLONG t;
#if defined(NTDDI_WIN8) && NTDDI_VERSION >= NTDDI_WIN8
	/* Windows 8, Windows Server 2012 and later. ---------------- */
	GetSystemTimePreciseAsFileTime( &tm );
#else
	/* Windows 2000 and later. ---------------------------------- */
	GetSystemTimeAsFileTime( &tm );
#endif
	t = ((ULONGLONG)tm.dwHighDateTime << 32) | (ULONGLONG)tm.dwLowDateTime;
	return (double)t / 10000000.0;

#elif (defined(__hpux) || defined(hpux)) || ((defined(__sun__) || defined(__sun) || defined(sun)) && (defined(__SVR4) || defined(__svr4__)))
	/* HP-UX, Solaris. ------------------------------------------ */
	return (double)gethrtime( ) / 1000000000.0;

#elif defined(__MACH__) && defined(__APPLE__)
	/* OSX. ----------------------------------------------------- */
	static double timeConvert = 0.0;
	if ( timeConvert == 0.0 )
	{
		mach_timebase_info_data_t timeBase;
		(void)mach_timebase_info( &timeBase );
		timeConvert = (double)timeBase.numer /
			(double)timeBase.denom /
			1000000000.0;
	}
	return (double)mach_absolute_time( ) * timeConvert;

#elif defined(_POSIX_VERSION)
	/* POSIX. --------------------------------------------------- */
#if defined(_POSIX_TIMERS) && (_POSIX_TIMERS > 0)
	{
		struct timespec ts;
#if defined(CLOCK_MONOTONIC_PRECISE)
		/* BSD. --------------------------------------------- */
		const clockid_t id = CLOCK_MONOTONIC_PRECISE;
#elif defined(CLOCK_MONOTONIC_RAW)
		/* Linux. ------------------------------------------- */
		const clockid_t id = CLOCK_MONOTONIC_RAW;
#elif defined(CLOCK_HIGHRES)
		/* Solaris. ----------------------------------------- */
		const clockid_t id = CLOCK_HIGHRES;
#elif defined(CLOCK_MONOTONIC)
		/* AIX, BSD, Linux, POSIX, Solaris. ----------------- */
		const clockid_t id = CLOCK_MONOTONIC;
#elif defined(CLOCK_REALTIME)
		/* AIX, BSD, HP-UX, Linux, POSIX. ------------------- */
		const clockid_t id = CLOCK_REALTIME;
#else
		const clockid_t id = (clockid_t)-1;	/* Unknown. */
#endif /* CLOCK_* */
		if ( id != (clockid_t)-1 && clock_gettime( id, &ts ) != -1 )
			return (double)ts.tv_sec +
				(double)ts.tv_nsec / 1000000000.0;
		/* Fall thru. */
	}
#endif /* _POSIX_TIMERS */

	/* AIX, BSD, Cygwin, HP-UX, Linux, OSX, POSIX, Solaris. ----- */
	struct timeval tm;
	gettimeofday( &tm, NULL );
	return (double)tm.tv_sec + (double)tm.tv_usec / 1000000.0;
#else
	return -1.0;		/* Failed. */
#endif
}
