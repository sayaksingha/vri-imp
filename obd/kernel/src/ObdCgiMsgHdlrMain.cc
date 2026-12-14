static const char* id = "@(#) $Id: ObdCgiMsgHdlrMain.cc,v 1.1.4.3 2016/04/12 21:59:53 shijuc Exp $";
//---------------------------------------------------------------------------------
// NAME        : IvrDbOperation.cc
//
// COPYRIGHT   : TSS -- Copyright (C) 2009 Tayana Software Solutions Pvt Ltd.,
//               All rights reserved. No part of this computer program
//               may be used or reproduced in any form by any
//               means without prior written permission of
//               Tayana Software Solutions Pvt Ltd.
//
// Originated  : Vijay M                                      Dated: 02-MAY-2013
//---------------------------------------------------------------------------------

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
//#include "Log.h"
#include "LogApi.h"
#include "ctrace.h"
#include "ProcessLock.h"

#include "ObdConstDef.h"
#include "ObdStructs.h"
#include "ObdUtil.h"
#include "ObdQueApi.h"
#include "ObdLimits.h"
#include "ObdDbManager.h"
#include "ObdConfigApi.h"
#include "Timer.h"

Log                 gLog;
CTrace              gTrace("TRACE_CGI_HTTP");
TEXT                gProcessName[MAX_PROCESS_NAME] = " ";
TEXT                gLogText[MAX_LOG_TEXT_LEN + 1] = "";

/** Convert a two-char hex string into the char it represents. **/
char x2c(char *what) {
   register char digit;

   digit = (what[0] >= 'A' ? ((what[0] & 0xdf) - 'A')+10 : (what[0] - '0'));
   digit *= 16;
   digit += (what[1] >= 'A' ? ((what[1] & 0xdf) - 'A')+10 : (what[1] - '0'));
   return(digit);
}

/** Reduce any %xx escape sequences to the characters they represent. **/
void unescape_url(char *url) {
   register int i,j;

   for(i=0,j=0; url[j]; ++i,++j) {
      if((url[i] = url[j]) == '%') {
         url[i] = x2c(&url[j+1]) ;
         j+= 2 ;
      }
   }
   url[i] = '\0' ;
}

char **getcgivars()
{
   register int i ;
   char *request_method ;
   int content_length;
   char *cgiinput ;
   char **cgivars ;
   char **pairlist ;
   int paircount ;
   char *nvpair ;
   char *eqpos ;

   // Depending on the request method, read all CGI input into cgiinput.
   request_method= getenv("REQUEST_METHOD") ;


   if (!strcmp(request_method, "GET") || !strcmp(request_method, "HEAD") ) {
      // Some servers apparently don't provide QUERY_STRING if it's empty, //
      // so avoid strdup()'ing a NULL pointer here.                      //
      char *qs ;
      qs= getenv("QUERY_STRING") ;
      cgiinput= strdup(qs  ? qs  : "") ;
   }
   else if (!strcmp(request_method, "POST")) {
      // strcasecmp() is not supported in Windows-- use strcmpi() instead
      if ( strcasecmp(getenv("CONTENT_TYPE"), "application/x-www-form-urlencoded")) {
         TERR(gTrace, printf("Content-Type: text/plain\n\n"););
         TERR(gTrace, printf("getcgivars(): Unsupported Content-Type.\n");) ;
         exit(1) ;
      }
      if ( !(content_length = atoi(getenv("CONTENT_LENGTH"))) ) {
         TERR(gTrace, printf("Content-Type: text/plain\n\n");) ;
         TERR(gTrace, printf("getcgivars(): No Content-Length was sent with the POST request.\n");) ;
         exit(1) ;
      }
      if ( !(cgiinput= (char *) malloc(content_length+1)) ) {
         TERR(gTrace, printf("Content-Type: text/plain\n\n"););
         TERR(gTrace, printf("getcgivars(): Couldn't malloc for cgiinput.\n");) ;
         exit(1) ;
      }
      if (!fread(cgiinput, content_length, 1, stdin)) {
         TERR(gTrace, printf("Content-Type: text/plain\n\n");) ;
         TERR(gTrace, printf("getcgivars(): Couldn't read CGI input from STDIN.\n");) ;
         exit(1) ;
      }
      cgiinput[content_length]='\0' ;
   }
   else {
      printf("Content-Type: text/plain\n\n") ;
      printf("getcgivars(): Unsupported REQUEST_METHOD.\n") ;
      exit(1) ;
   }

   // Change all plusses back to spaces. //
   for (i=0; cgiinput[i]; i++) if (cgiinput[i] == '+') cgiinput[i] = ' ' ;

   // First, split on "&" and ";" to extract the name-value pairs into //
   //   pairlist.                                                      //
   pairlist= (char **) malloc(256*sizeof(char **)) ;
   paircount= 0 ;
   nvpair= strtok(cgiinput, "&;") ;
   while (nvpair) {
      pairlist[paircount++]= strdup(nvpair) ;
      if (!(paircount%256))
         pairlist= (char **) realloc(pairlist,(paircount+256)*sizeof(char **)) ;
      nvpair= strtok(NULL, "&;") ;
   }
   pairlist[paircount]= 0 ;    // terminate the list with NULL //

   // Then, from the list of pairs, extract the names and values. //
   cgivars= (char **) malloc((paircount*2+1)*sizeof(char **));
   for (i= 0; i<paircount; i++)
   {
      if ((eqpos=strchr(pairlist[i], '=')) )
      {
         *eqpos= '\0' ;
         unescape_url(cgivars[i*2+1]= strdup(eqpos+1)) ;
      } else {
         unescape_url(cgivars[i*2+1]= strdup("")) ;
      }
      unescape_url(cgivars[i*2]= strdup(pairlist[i])) ;
   }
   cgivars[paircount*2]= 0 ;   // terminate the list with NULL /

   // Free anything that needs to be freed. //
   free(cgiinput) ;
   for (i=0; pairlist[i]; i++) free(pairlist[i]) ;
   free(pairlist) ;

   // Return the list of name-value strings. //
   return cgivars ;
}

void PrintError(int lErrorCode, TEXT* ErrMsg,INT16 lAppName)
{
   printf(" ");
   printf("<?xml version=\"1.0\"?>\n");
   printf("<vxml version=\"2.0\" CampaignId=\"%d\" xmlns=\"http://www.w3.org/2001/vxml\">\n", lAppName);
   printf("<form>\n");
   printf("<block>\n");
   printf("<var name=\"Result\" expr=\"%d\"/>\n", lErrorCode);
   if(strlen(ErrMsg) > 0 || ErrMsg[0] != '\0')
   {
      printf("<var name=\"ErrMsg\" expr=\"'%s'\"/>\n", ErrMsg);
      printf("<return namelist=\"Result ErrMsg\"/>\n");
   }
   else
      printf("<return namelist=\"Result\"/>\n");
   printf("</block>");
   printf("</form>\n");
   printf("</vxml>\n");

   exit(0);
}
//-------------------------------------------------------------
// METHOD         : main
// DESCRIPTION    :
// PARAMETER      :
// RETURN         : BOOLEAN
//-------------------------------------------------------------
int main(int argc,char* argv[])
{
   char            **cgivars ;
   //TEXT            lAppName[IVR_MAX_DB_NAME_LEN + 1]     = "";
   
   ObdDbManager    lObdDbManager;
   DbErrorCodes    lDbErr = DB_NO_ERR;
   ObdSchedule     lObdSchedule;
   INT32           lClntId;


   memset(&lObdSchedule, 0, sizeof(ObdSchedule));

   strcpy( gProcessName, basename(argv[0]));

   printf("Content-type: text/xml\r\n\r\n") ;

   if(gLog.Init()== false)
   {
      PrintError(99, "Failed to Initialize log object. Exiting..CPID ", lObdSchedule.obdCampaign.campId);
      snprintf(gLogText, MAX_LOG_TEXT_LEN ,
            "Failed to Initialize log object. Exiting..\n");
      gLog.GenerateLog(GSYS04, gLogText);
      return 0;
   }
   gLog.SetProcessName(gProcessName);
   
   if(DB_NO_ERR != lObdDbManager.Init ()) 
   {
      snprintf(gLogText, MAX_LOG_TEXT_LEN ,
            "Failed to Initialize DbManager. Exiting..\n");
      gLog.GenerateLog(GSYS04, gLogText);
      snprintf(gLogText, MAX_LOG_TEXT_LEN ,
            "Db Connect Err\n");
      PrintError(HTTP_DB_CONNECT_FAILED, gLogText, lObdSchedule.obdCampaign.campId);
      return 0;
   }

   cgivars = getcgivars();

   for(int i=0; cgivars[i]; i+=2)
   {
      if(strncasecmp(cgivars[i], "uname", sizeof("uname")) == 0)
         strcpy(lObdSchedule.username, cgivars[i+1]);
      else if(strncasecmp(cgivars[i], "password", sizeof("password")) == 0)
         strcpy(lObdSchedule.password, cgivars[i+1]);
      else if(strncasecmp(cgivars[i], "campid", sizeof("campid")) == 0)
         lObdSchedule.obdCampaign.campId = atoi(cgivars[i+1]);
      else if(strncasecmp(cgivars[i], "dialnumber", sizeof("dialnumber")) == 0)
         strcpy(lObdSchedule.dialNumber, cgivars[i+1]);
      else if(strncasecmp(cgivars[i], "param1", sizeof("param1")) == 0)
         strcpy(lObdSchedule.param1, cgivars[i+1]);
      else if(strncasecmp(cgivars[i], "param2", sizeof("param2")) == 0)
         strcpy(lObdSchedule.param2, cgivars[i+1]);
      else if(strncasecmp(cgivars[i], "param3", sizeof("param3")) == 0)
         strcpy(lObdSchedule.param3, cgivars[i+1]);
      else if(strncasecmp(cgivars[i], "param4", sizeof("param4")) == 0)
         strcpy(lObdSchedule.param4, cgivars[i+1]);
      else if(strncasecmp(cgivars[i], "param5", sizeof("param5")) == 0)
         strcpy(lObdSchedule.param5, cgivars[i+1]);
   }

   lObdSchedule.callAttemp         = 0;
   lObdSchedule.scheduleMode       = 0;
   lObdSchedule.scheduleStatus     = 0;
   lObdSchedule.errId              = 0;

   TEXT lUserName[20]    = "";
   TEXT lPasswd[20]      = "";

   if(lObdSchedule.username[0] == '\0' || strlen(lObdSchedule.username) == 0)
      PrintError(HTTP_INV_USER_NAME, "Invalid UserName or Password", lObdSchedule.obdCampaign.campId);
   if(lObdSchedule.password[0] == '\0' || strlen(lObdSchedule.password) == 0)
      PrintError(HTTP_INV_PASSWORD, "Invalid UserName or Password", lObdSchedule.obdCampaign.campId);
   if(lObdSchedule.dialNumber[0] == '\0' || strlen(lObdSchedule.dialNumber) == 0)
      PrintError(HTTP_INV_MSISDN, "Invalid Msisdn ", lObdSchedule.obdCampaign.campId);


   if(DB_NO_ERR != lObdDbManager.FetchSchedDet(lObdSchedule, lClntId, lUserName, lPasswd))  
   {
      snprintf(gLogText, MAX_LOG_TEXT_LEN ,
            "Invalid Campaign Id. Exiting..\n");
      gLog.GenerateLog(OBD_CGI01, gLogText);

      PrintError(HTTP_INV_CAMP_ID, gLogText, lObdSchedule.obdCampaign.campId);
      return 0;
   }

   if(strncmp(lUserName, lObdSchedule.username, sizeof(lObdSchedule.username)) != 0)
   {
      snprintf(gLogText, MAX_LOG_TEXT_LEN ,
            "Invalid UserName/Password. Exiting..\n");
      gLog.GenerateLog(OBD_CGI02, gLogText);
      PrintError(HTTP_INV_USER_NAME, "Invalid UserName or Password", lObdSchedule.obdCampaign.campId);
      return 0;
   }
   
   if(strncmp(lPasswd, lObdSchedule.password, sizeof(lObdSchedule.password)) != 0)
   {
      snprintf(gLogText, MAX_LOG_TEXT_LEN ,
            "Invalid UserName/Password. Exiting..\n");
      gLog.GenerateLog(OBD_CGI02, gLogText);
      PrintError(HTTP_INV_PASSWORD, "Invalid UserName or Password ", lObdSchedule.obdCampaign.campId);
      return 0;
   }

   UINT32 ltemptimeSecs;
   time_t ltimeptr;
   ltimeptr = time(NULL);
   ltemptimeSecs = (UINT32)ltimeptr; 

   if(ltemptimeSecs >= lObdSchedule.StartTime)
      lObdSchedule.StartTime = ltemptimeSecs;

   lDbErr = lObdDbManager.InsertHttpSched(lObdSchedule);
   
   if(DB_NO_ERR != lDbErr)
   {
      snprintf(gLogText, MAX_LOG_TEXT_LEN ,
            "Record Insert Failed Exiting..\n");
      gLog.GenerateLog(OBD_CGI03, gLogText);
      
      PrintError(lDbErr, "Record Insert Failed", lObdSchedule.obdCampaign.campId);
   }
   else
   {
      snprintf(gLogText, MAX_LOG_TEXT_LEN ,
            "Request Accepted..\n");
      gLog.GenerateLog(OBD_CGI04, gLogText);
      PrintError(lDbErr, "Request Accepted", lObdSchedule.obdCampaign.campId);
   }
   return 0;
}

