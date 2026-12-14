# @(#) $Id: Makefile,v 1.1.4.3 2016/04/12 21:59:58 shijuc Exp $

ROOTDIR = $(PROJ_HOME)

include $(ROOTDIR)/makeutil/header.mod

#DEFS += -DCOMMONOAM

########################################################################
# define the list of source files.
SRCS = StubSendClPrReq.cc\
       StubResPool.cc\
       StubSharedPool.cc\
       StubRespMsgWrite.cc\
       StubSendRsp.cc\
       StubChannelPool.cc\
       StubReadAlert.cc\
       StubWriteAlertReq.cc\

#StubCgiHttpLoad.cc\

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
				-I /usr/include/tirpc\
				-I $(UTILDIR)/shmq/include \
				-I $(UTILDIR)/semaphore/include \
				-I $(UTILDIR)/datastructures/include \
				-I $(UTILDIR)/strtok/include \
				-I $(UTILDIR)/socket/include \
				-I $(UTILDIR)/trace/include \
				-I $(UTILDIR)/timer/include \
				-I $(UTILDIR)/octet/include/ \
				-I $(UTILDIR)/filedeletion/include \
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
        LIBDL=-ldl
        LIBPTHREAD=/usr/lib64/libpthread.so
        LIBSSL=/usr/lib64/libssl.so
        LIBCURL=/usr/lib64/libcurl.so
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
				$(PROJ_HOME)/db/lib/libIvrDbMgr.a\
				$(PROJ_HOME)/ivrutil/lib/libIvrUtil.a\
				$(PROJ_HOME)/obd/obdutil/lib/libObdUtil.a\
				$(PROJ_HOME)/obd/obdutil/lib/libObdResPool.a\
				$(PROJ_HOME)/obd/obdutil/lib/libObdSharePool.a\
            $(PROJ_HOME)/obd/db/lib/libObdDbMgr.a\
            $(TPDIR)/SQLAPI/lib/libsqlapi.a\
            $(PROJ_HOME)/billing/lib/libBillingApi.a\
            $(PROJ_HOME)/obd/obdutil/lib/libObdChannApi.a

LIBDIR = lib

########################################################################
# list of generated object files.
OBJS1 = StubCgiHttpLoad.o 

OBJS1 := $(OBJS1:%=$(OBJDIR)/%)

# list of libraries.
LIBS1  = 
        
# output file name.
OFILE1 = OBD_STUB_HTTP

# Program dependencies
$(OFILE1): $(BINDIR)/$(OFILE1)
$(BINDIR)/$(OFILE1): $(OBJS1) $(LIBS1)

########################################################################
# list of generated object files
OBJS2 = StubPq.o

OBJS2 := $(OBJS2:%=$(OBJDIR)/%)

# list of libraries.
LIBS2 = 

# output file name.
OFILE2 = OBD_STUB_Priority

# Program dependencies
$(OFILE2): $(BINDIR)/$(OFILE2)
$(BINDIR)/$(OFILE2): $(OBJS2) $(LIBS2)

########################################################################
# list of generated object files
OBJS3 = StubSendClPrReq.o 

OBJS3 := $(OBJS3:%=$(OBJDIR)/%)

# list of libraries.
LIBS3 = 

# output file name.
OFILE3 = OBD_STUB_SendClPrReq

# Program dependencies
$(OFILE3): $(BINDIR)/$(OFILE3)
$(BINDIR)/$(OFILE3): $(OBJS3) $(LIBS3)

########################################################################
# list of generated object files
OBJS4 = StubResPool.o

OBJS4 := $(OBJS4:%=$(OBJDIR)/%)

# list of libraries.
LIBS4 = 

# output file name.
OFILE4 = OBD_STUB_ResPoolOpt

# Program dependencies
$(OFILE4): $(BINDIR)/$(OFILE4)
$(BINDIR)/$(OFILE4): $(OBJS4) $(LIBS4)

########################################################################
# list of generated object files
OBJS5 = StubSharedPool.o

OBJS5 := $(OBJS5:%=$(OBJDIR)/%)

# list of libraries.
LIBS5 = 

# output file name.
OFILE5 = OBD_STUB_SharePoolOpt

# Program dependencies
$(OFILE5): $(BINDIR)/$(OFILE5)
$(BINDIR)/$(OFILE5): $(OBJS5) $(LIBS5)
########################################################################
#List of generated object files
OBJS6 = StubRespMsgWrite.o

OBJS6 := $(OBJS6:%=$(OBJDIR)/%)

# list of libraries.
LIBS6 =

# output file name.
OFILE6 = OBD_STUB_RespMsgWrite

# Program dependencies
$(OFILE6): $(BINDIR)/$(OFILE6)
$(BINDIR)/$(OFILE6): $(OBJS6) $(LIBS6)
########################################################################
#List of generated object files
OBJS7 = StubSendRsp.o

OBJS7 := $(OBJS7:%=$(OBJDIR)/%)

# list of libraries.
LIBS7 =

# output file name.
OFILE7 = OBD_STUB_SendSchdRsp

# Program dependencies
$(OFILE7): $(BINDIR)/$(OFILE7)
$(BINDIR)/$(OFILE7): $(OBJS7) $(LIBS7)

########################################################################
#List of generated object files
OBJS8 = StubChannelPool.o

OBJS8 := $(OBJS8:%=$(OBJDIR)/%)

# list of libraries.
LIBS8 =

# output file name.
OFILE8 = OBD_STUB_ChannelPool

# Program dependencies
$(OFILE8): $(BINDIR)/$(OFILE8)
$(BINDIR)/$(OFILE8): $(OBJS8) $(LIBS8)

########################################################################
#List of generated object files
OBJS9 = StubReadAlert.o

OBJS9 := $(OBJS9:%=$(OBJDIR)/%)

# list of libraries.
LIBS9 =

# output file name.
OFILE9 = OBD_STUB_ReadAlert

# Program dependencies
$(OFILE9): $(BINDIR)/$(OFILE9)
$(BINDIR)/$(OFILE9): $(OBJS9) $(LIBS9)

########################################################################
#List of generated object files
OBJS10 = StubWriteAlertReq.o

OBJS10 := $(OBJS10:%=$(OBJDIR)/%)

# list of libraries.
LIBS10 =

# output file name.
OFILE10 = OBD_STUB_WriteAlertReq

# Program dependencies
$(OFILE10): $(BINDIR)/$(OFILE10)
$(BINDIR)/$(OFILE10): $(OBJS10) $(LIBS10)

########################################################################
#List of all object files
OBJS = $(OBJS3) $(OBJS4) $(OBJS5) $(OBJS6) $(OBJS7) $(OBJS8) $(OBJS9) $(OBJS10)

########################################################################
# List of all libraries to be created
OLIB = 
OLIB := $(OLIB:%=$(LIBDIR)/%)

########################################################################
# List of all executables to be created
#PROG = $(OFILE3) $(OFILE4) $(OFILE5) $(OFILE6) $(OFILE7) $(OFILE8) $(OFILE9)
#PROG := $(PROG:%=$(BINDIR)/%)

STUBS = $(OFILE3) $(OFILE4) $(OFILE5) $(OFILE6) $(OFILE7) $(OFILE8) $(OFILE9) $(OFILE10)
STUBS := $(STUBS:%=$(BINDIR)/%)
########################################################################

include $(ROOTDIR)/makeutil/footer.mod
# DO NOT DELETE
