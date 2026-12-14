# @(#) $Id: Makefile,v 1.1.4.3 2016/04/12 21:59:52 shijuc Exp $

ROOTDIR = $(PROJ_HOME)

include $(ROOTDIR)/makeutil/header.mod

########################################################################
# define the list of source files.
SRCS = ObdSchedulerMain.cc\
       ObdScheduler.cc\
       ObdCgiMsgHdlrMain.cc\
       ObdClientTptInfoLoaderMain.cc\
       ObdClientTptInfoLoader.cc\
       ObdResetChannelTptMain.cc\
       ObdDisp.cc\
       ObdClientPrMgr.cc\
       ObdClientPrMgrMain.cc\
       ObdSchdlRespHandler.cc\
       ObdSchdlRespHandlerMain.cc\
       ObdCallFlowMain.cc\
       Obdtype1CallFlow.cc\
       Obdtype2CallFlow.cc\
       Obdtype3CallFlow.cc\
       Obdtype4CallFlow.cc\
       ObdClientAlrtMgr.cc\
       ObdClientAlrtMgrMain.cc\
       ObdCampAlrtMgr.cc\
       ObdCampAlrtMgrMain.cc\
       ObdAlertMsgHdlr.cc\
       ObdAlertMsgHdlrMain.cc\

SRCS := $(SRCS:%=$(SRCDIR)/%)

########################################################################
# define the include flags.
INCLFLAGS = -I include\
				-I $(PROJ_HOME)/obd/obdutil/include\
				-I $(PROJ_HOME)/obd/include\
				-I $(PROJ_HOME)/include\
            -I $(PROJ_HOME)/db/include\
				-I $(PROJ_HOME)/ivrutil/include\
				-I $(PROJ_HOME)/obd/db/include\
            -I $(CGW_HOME)/include \
            -I $(CGW_HOME)/cgwapi/include \
            -I $(CGW_HOME)/cgwutil/include \
            -I $(GGI_HOME)/include \
            -I $(GGI_HOME)/ggiutil/include \
            -I $(GGI_HOME)/db/include \
            -I $(GATEWAY_HOME)/base/include\
            -I $(GATEWAY_HOME)/include\
				-I $(TPDIR)/SQLAPI/include \
				-I $(UTILDIR)/include \
				-I $(UTILDIR)/msgq/include \
				-I $(UTILDIR)/shmq/include \
				-I $(UTILDIR)/semaphore/include \
				-I $(UTILDIR)/datastructures/include \
				-I $(UTILDIR)/strtok/include \
				-I $(UTILDIR)/socket/include \
				-I $(UTILDIR)/trace/include \
				-I $(UTILDIR)/timer/include \
				-I $(UTILDIR)/octet/include/ \
				-I $(UTILDIR)/filedeletion/include \
				-I /usr/include/tirpc\
				-I $(UTILDIR)/configinfo/include \
				-I $(UTILDIR)/protocolstack/include \
				-I $(UTILDIR)/diskmonitor/include \
				-I $(UTILDIR)/processlock/include \
				-I $(UTILDIR)/diskbuffer/include \
				-I $(UTILDIR)/log/include\
				-I $(UTILDIR)/db/include\
				-I $(UTILDIR)/tssutil/include\
				-I $(UTILDIR)/peg/include\
            -I $(SS7_HOME)/include\
            -I $(SS7_HOME)/ss7util/include\
            -I $(SS7_HOME)/Telesoft/include \
            -I $(SS7_HOME)/db/include \


########################################################################
# define the library flags.

ifneq (,$(findstring 64,$(shell getconf LONG_BIT) ))
        LIBPTHREAD=/usr/lib64/libpthread.so
        LIBSSL=/usr/lib64/libssl.so
        LIBCURL=/usr/lib64/libcurl.so
	LIBDL=-ldl
else
        LIBDL=/usr/lib/libdl.a
        LIBPTHREAD=/usr/lib/libpthread.so
        LIBSSL=/usr/lib/libssl.so
        LIBCURL=/usr/lib/libcurl.so
endif

LIBFLAGS =  $(LIBDL)\
	    $(LIBSSL)\
	    $(LIBPTHREAD)\
	    $(LIBCURL)\
            $(GGI_HOME)/ggiutil/lib/libGgiUtil.a \
            $(GGI_HOME)/ggiutil/lib/libGgiApi.a \
            $(GGI_HOME)/db/lib/libGgiDb.a\
				$(UTILDIR)/lib/libutil.a \
				$(PROJ_HOME)/ivrutil/lib/libIvrUtil.a\
				$(PROJ_HOME)/obd/obdutil/lib/libObdUtil.a\
            $(PROJ_HOME)/obd/obdutil/lib/libObdResPool.a\
            $(PROJ_HOME)/obd/obdutil/lib/libObdSharePool.a\
            $(PROJ_HOME)/obd/obdutil/lib/libObdChannelTpt.a\
            $(PROJ_HOME)/obd/obdutil/lib/libObdChannApi.a\
            $(MEDIA_HOME)/media/interface/lib/libIvrMedia.a\
            $(MEDIA_HOME)/media/mediautil/lib/libMediaUtil.a\
            $(PROJ_HOME)/obd/db/lib/libObdDbMgr.a\
            $(TPDIR)/SQLAPI/lib/libsqlapi.a\
            $(PROJ_HOME)/billing/lib/libBillingApi.a\

#				$(PROJ_HOME)/obd/obdutil/lib/libObdPq.a\
				$(PROJ_HOME)/obd/obdutil/lib/libObdResPq.a\
            $(PROJ_HOME)/obd/obdutil/lib/libObdChannelTptHT.a\
				$(PROJ_HOME)/db/lib/libIvrDbMgr.a\

LIBDIR = lib

########################################################################
# list of generated object files.
OBJS1 = ObdSchedulerMain.o ObdScheduler.o ObdDisp.o

OBJS1 := $(OBJS1:%=$(OBJDIR)/%)

# list of libraries.
LIBS1  =  

# output file name.
OFILE1 = OBD_Scheduler

# Program dependencies
$(OFILE1): $(BINDIR)/$(OFILE1)
$(BINDIR)/$(OFILE1): $(OBJS1) $(LIBS1)

########################################################################
# list of generated object files.
OBJS2 = ObdCgiMsgHdlrMain.o 

OBJS2 := $(OBJS2:%=$(OBJDIR)/%)

# list of libraries.
LIBS2 = 

# output file name.
OFILE2 = OBD_CgiMsgHdlr 

# Program dependencies
$(OFILE2): $(BINDIR)/$(OFILE2)
$(BINDIR)/$(OFILE2): $(OBJS2) $(LIBS2)

########################################################################
# list of generated object files
OBJS3 = ObdClientTptInfoLoaderMain.o ObdClientTptInfoLoader.o 

OBJS3 := $(OBJS3:%=$(OBJDIR)/%)

# list of libraries.
LIBS3 = 

# output file name.
OFILE3 = OBD_ClientTptInfoLoader

# Program dependencies
$(OFILE3): $(BINDIR)/$(OFILE3)
$(BINDIR)/$(OFILE3): $(OBJS3) $(LIBS3)

########################################################################
# list of generated object files
OBJS4 = ObdResetChannelTptMain.o

OBJS4 := $(OBJS4:%=$(OBJDIR)/%)

# list of libraries.
LIBS4 = 

# output file name.
OFILE4 = OBD_ResetChannelTpt

# Program dependencies
$(OFILE4): $(BINDIR)/$(OFILE4)
$(BINDIR)/$(OFILE4): $(OBJS4) $(LIBS4)
########################################################################
# list of generated object files
OBJS6 = 

OBJS6 := $(OBJS6:%=$(OBJDIR)/%)

# list of libraries.
LIBS6 =

# output file name.
OFILE6 = 

# Program dependencies
$(OFILE6): $(BINDIR)/$(OFILE6)
$(BINDIR)/$(OFILE6): $(OBJS6) $(LIBS6)

########################################################################
# list of generated object files
OBJS7 = ObdClientPrMgrMain.o ObdClientPrMgr.o

OBJS7 := $(OBJS7:%=$(OBJDIR)/%)

# list of libraries.
LIBS7 =

# output file name.
OFILE7 = OBD_ClientPrMgr

# Program dependencies
$(OFILE7): $(BINDIR)/$(OFILE7)
$(BINDIR)/$(OFILE7): $(OBJS7) $(LIBS7)

########################################################################
# list of generated object files
OBJS8 = ObdSchdlRespHandlerMain.o ObdSchdlRespHandler.o

OBJS8 := $(OBJS8:%=$(OBJDIR)/%)

# list of libraries.
LIBS8 =

# output file name.
OFILE8 = OBD_RspHdlr

# Program dependencies
$(OFILE8): $(BINDIR)/$(OFILE8)
$(BINDIR)/$(OFILE8): $(OBJS8) $(LIBS8)

########################################################################
# list of generated object files
OBJS9 =  ObdCallFlowMain.o  Obdtype1CallFlow.o Obdtype2CallFlow.o Obdtype3CallFlow.o Obdtype4CallFlow.o
OBJS9 := $(OBJS9:%=$(OBJDIR)/%)

# list of libraries.
LIBS9 =

# output file name.
OFILE9 = OBD_CallFlowBuilder

# Program dependencies
$(OFILE9): $(BINDIR)/$(OFILE9)
$(BINDIR)/$(OFILE9): $(OBJS9) $(LIBS9)

########################################################################
# list of generated object files
OBJS11 =  ObdClientAlrtMgr.o  ObdClientAlrtMgrMain.o

OBJS11 := $(OBJS11:%=$(OBJDIR)/%)

# list of libraries.
LIBS11 = $(PROJ_HOME)/obd/db/lib/libObdDbMgr.a

# output file name.
OFILE11 = OBD_ClientAlertMgr

# Program dependencies
$(OFILE11): $(BINDIR)/$(OFILE11)
$(BINDIR)/$(OFILE11): $(OBJS11) $(LIBS11)

########################################################################
# list of generated object files
OBJS12 =  ObdCampAlrtMgr.o  ObdCampAlrtMgrMain.o

OBJS12 := $(OBJS12:%=$(OBJDIR)/%)

# list of libraries.
LIBS12 = $(PROJ_HOME)/obd/db/lib/libObdDbMgr.a

# output file name.
OFILE12 = OBD_CampAlertMgr

# Program dependencies
$(OFILE12): $(BINDIR)/$(OFILE12)
$(BINDIR)/$(OFILE12): $(OBJS12) $(LIBS12)

########################################################################
# list of generated object files
OBJS13 =  ObdAlertMsgHdlr.o  ObdAlertMsgHdlrMain.o

OBJS13 := $(OBJS13:%=$(OBJDIR)/%)

# list of libraries.
LIBS13 = 
# output file name.
OFILE13 = OBD_AlertMsgHdlr

# Program dependencies
$(OFILE13): $(BINDIR)/$(OFILE13)
$(BINDIR)/$(OFILE13): $(OBJS13) $(LIBS13)
########################################################################

# List of all object files
OBJS = $(OBJS1) $(OBJS2) $(OBJS3) $(OBJS4) $(OBJS5) $(OBJS7) $(OBJS8)\
$(OBJS9) $(OBJS10) $(OBJS11) $(OBJS12) $(OBJS13)

########################################################################
# List of all libraries to be created
OLIB = 
OLIB := $(OLIB:%=$(LIBDIR)/%)

########################################################################
# List of all executables to be created
PROG = $(OFILE1) $(OFILE2) $(OFILE3) $(OFILE4) $(OFILE5) $(OFILE7) $(OFILE8)\
$(OFILE9) $(OFILE10) $(OFILE11) $(OFILE12) $(OFILE13)
PROG := $(PROG:%=$(BINDIR)/%)
########################################################################

include $(ROOTDIR)/makeutil/footer.mod
# DO NOT DELETE
