# @(#) $Id: Makefile,v 1.1.4.3 2016/04/12 21:59:55 shijuc Exp $
 
ROOTDIR = $(PROJ_HOME)

include $(ROOTDIR)/makeutil/header.mod

#DEFS +=  -Danand

#################################################################
# define the list of source files.
SRCS =   ObdUtil.cc\
         ObdConfigApi.cc\
         ObdQueApi.cc\
         ObdThrottleMgr.cc\
         ObdPriorityInt.cc\
         ObdShmReservedPool.cc\
         ObdShmSharedPool.cc\
         ObdChannelPool.cc         
         
SRCS := $(SRCS:%=$(SRCDIR)/%)

#################################################################
# define the include flags.
INCLFLAGS = -I include\
            -I $(ROOTDIR)/include\
            -I $(ROOTDIR)/ivrutil/include\
            -I $(ROOTDIR)/obd/include\
            -I $(ROOTDIR)/obd/db/include\
            -I $(ROOTDIR)/obd/kernel/include\
				-I $(SS7_HOME)/include\
				-I $(SS7_HOME)/TDAPI/include\
            -I $(SS7_HOME)/include\
            -I $(SS7_HOME)/ss7util/include\
	    -I /usr/include/tirpc\
            -I $(GGI_HOME)/include\
            -I $(GATEWAY_HOME)/base/include\
            -I $(GATEWAY_HOME)/include\
            -I $(UTILDIR)/include\
            -I $(UTILDIR)/octet/include\
            -I $(UTILDIR)/timer/include\
            -I $(UTILDIR)/datastructures/include\
            -I $(UTILDIR)/configinfo/include\
            -I $(UTILDIR)/trace/include\
            -I $(UTILDIR)/socket/include\
            -I $(UTILDIR)/msgq/include\
            -I $(UTILDIR)/shmq/include\
            -I $(UTILDIR)/strtok/include\
            -I $(UTILDIR)/processlock/include\
            -I $(UTILDIR)/protocolstack/include\
            -I $(UTILDIR)/semaphore/include\
            -I $(UTILDIR)/log/include\
	    -I $(UTILDIR)/db/include\
	    -I $(UTILDIR)/tssutil/include\
	    -I $(UTILDIR)/peg/include\
	    -I $(CGW_HOME)/include \
            -I $(CGW_HOME)/cgwutil/include \
            -I $(CGW_HOME)/cgwapi/include \
            -I $(TPDIR)/TDAPI1800/include\
            -I $(TPDIR)/SQLAPI/include\
				-I $(SS7_HOME)/include\
				-I $(SS7_HOME)/Telesoft/include\
				-I $(SS7_HOME)/ss7util/include

#################################################################
# define the library flags.
LIBFLAGS = 

LIBDIR = lib


#################################################################
# list of generated object files.
OBJS1 = ObdUtil.o\
        ObdConfigApi.o\
        ObdQueApi.o

OBJS1 := $(OBJS1:%=$(OBJDIR)/%)

# list of libraries.
LIBS1 = 

# output file name.
OFILE1 = libObdUtil.a

# Program dependencies
$(OFILE1): $(LIBDIR)/$(OFILE1)
$(LIBDIR)/$(OFILE1): $(OBJS1) $(LIBS1)

#################################################################
# list of generated object files.
OBJS2 = ObdThrottleMgr.o

OBJS2 := $(OBJS2:%=$(OBJDIR)/%)

# list of libraries.
LIBS2 = 

# output file name.
OFILE2 = libObdChannelTpt.a

# Program dependencies
$(OFILE2): $(LIBDIR)/$(OFILE2)
$(LIBDIR)/$(OFILE2): $(OBJS2) $(LIBS2)

#################################################################
# list of generated object files.
OBJS3 = ObdPriorityInt.o ObdChannelPool.o

OBJS3 := $(OBJS3:%=$(OBJDIR)/%)

# list of libraries.
LIBS3 = 

# output file name.
OFILE3 = libObdChannApi.a

# Program dependencies
$(OFILE3): $(LIBDIR)/$(OFILE3)
$(LIBDIR)/$(OFILE3): $(OBJS3) $(LIBS3)

#################################################################
# list of generated object files.
OBJS4 = ObdShmReservedPool.o

OBJS4 := $(OBJS4:%=$(OBJDIR)/%)

# list of libraries.
LIBS4 = 

# output file name.
OFILE4 = libObdResPool.a

# Program dependencies
$(OFILE4): $(LIBDIR)/$(OFILE4)
$(LIBDIR)/$(OFILE4): $(OBJS4) $(LIBS4)

#################################################################
# list of generated object files.
OBJS5 = ObdShmSharedPool.o

OBJS5 := $(OBJS5:%=$(OBJDIR)/%)

# list of libraries.
LIBS5 = 

# output file name.
OFILE5 = libObdSharePool.a

# Program dependencies
$(OFILE5): $(LIBDIR)/$(OFILE5)
$(LIBDIR)/$(OFILE5): $(OBJS5) $(LIBS5)

#################################################################
# list of generated object files.
OBJS6 = 

OBJS6 := $(OBJS6:%=$(OBJDIR)/%)

# list of libraries.
LIBS6 = 

# output file name.
OFILE6 = 

# Program dependencies
$(OFILE6): $(LIBDIR)/$(OFILE6)
$(LIBDIR)/$(OFILE6): $(OBJS6) $(LIBS6)

################################################################# 
# List of all object files
OBJS = $(OBJS1) $(OBJS2) $(OBJS3) $(OBJS4) $(OBJS5) #$(OBJS6) 

################################################################# 
# List of all executables to be created
PROG = 
PROG := $(PROG:%=$(BINDIR)/%)  

################################################################# 
# List of all libraries to be created
OLIB = $(OFILE1) $(OFILE2) $(OFILE3) $(OFILE4) $(OFILE5) #$(OFILE6)
OLIB := $(OLIB:%=$(LIBDIR)/%)

#################################################################

include $(ROOTDIR)/makeutil/footer.mod
