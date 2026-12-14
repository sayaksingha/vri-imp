//  @(#) $Id: TemplateThreadPool.h,v 1.1.1.1.2.1 2016/03/01 02:18:37 mrafi Exp $

#include <iostream>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/time.h>
#include <string.h>

#ifndef _INCL_THREAD_POOL
#define _INCL_THREAD_POOL

// maximum number of threads allowed in a pool
#define MAXT_IN_POOL 200

// maximum memory which can be allocated for Job Queue
#define MAX_QUEUE_MEMORY_SIZE 262144  //256K
//TBC: Modified for testing purpose only
//#define MAX_QUEUE_MEMORY_SIZE 1024  //256K
using namespace std;
template <class TClass> class TSpecificFunctor 
{
   typedef void (TClass::*dispatch_fn)(void *);
   typedef void *threadpool;

   private:

   typedef enum {
      ALL_RUN, ALL_EXIT
   } poolstate_t;


   typedef struct queueNode
   {
      dispatch_fn func_to_dispatch;
      void * func_arg;
      dispatch_fn cleanup_func;
      void * cleanup_arg;
      queueNode * next;
      queueNode * prev;
   } queueNode;

   typedef struct queueHead
   {
      queueNode * head;
      queueNode * tail;
      queueNode * freeHead;
      queueNode * freeTail;
      int capacity;
      int max_capacity;
   } queueHead;

   // ThreadPool Structure
   typedef struct _threadpool_st {
      struct timeval  created;    // When the threadpool was created.
      pthread_t      *array;      // The threads themselves.

      pthread_mutex_t mutex;      // protects all vars declared below.
      pthread_cond_t  job_posted; // dispatcher: "Hey guys, there's a job!"
      pthread_cond_t  job_taken;  // a worker: "Got it!"

      poolstate_t     state;      // Threads check this before getting job.
      int             arrsz;      // Number of entries in array.
      int             live;       // Number of live threads in pool (when
      //   pool is being destroyed, live<=arrsz)

      queueHead      *theQueue;      // queue of work orders
   } _threadpool;

   static TClass *pt2Object; // pointer to object

   queueHead * makeQueue(int initial_cap);
   //void makeQueue(queueHead *, int initial_cap);

   static void addWorkOrder(queueHead * theQueue, dispatch_fn func1, void * arg1, dispatch_fn func2, void * arg2);

   static void getWorkOrder(queueHead * theQueue, dispatch_fn * func1, void ** arg1, dispatch_fn * func2, void ** arg2);

   static int canAcceptWork(queueHead * theQueue);

   static int isJobAvailable(queueHead * theQueue);

   /**
    * create_threadpool creates a fixed-sized thread
    * pool.  If the function succeeds, it returns a (non-NULL)
    * "threadpool", else it returns NULL.
    */

   threadpool tp;
   threadpool create_threadpool(int num_threads_in_pool);

   public:

   // constructor - takes pointer to an object and pointer to a member and stores
   // them in two private variables
   TSpecificFunctor(){}

   TSpecificFunctor(TClass *_pt2Object, int num_threads_in_pool);
//   { pt2Object = _pt2Object; tp=create_threadpool(num_threads_in_pool);}

   TSpecificFunctor(int num_threads_in_pool)
   { tp=create_threadpool(num_threads_in_pool);}

   void AddObject(TClass *_pt2Object, int num_threads_in_pool)
   { pt2Object = _pt2Object; tp=create_threadpool(num_threads_in_pool);}

   /**
    * dispatch sends a thread off to do some work.  If
    * all threads in the pool are busy, dispatch will
    * block until a thread becomes free and is dispatched.
    *
    * Once a thread is dispatched, this function returns
    * immediately.
    *
    * The dispatched thread calls into the function
    * "dispatch_to_here" with argument "arg".
    */
   void dispatch(threadpool from_me, dispatch_fn dispatch_to_here, void *arg);
   void dispatch(dispatch_fn dispatch_to_here, void *arg)
   {
      dispatch(tp, dispatch_to_here, arg);
   };

   /**
    * Works the same as dispatch, but enables the user to define cleanup handlers in
       * cases of immediate cancel.  The cleanup handler function (cleaner_func) is
       * executed automatically with cleaner_arg as the argument after the
       * dispatch_to_here function is done; in the case that destroy_threadpool_immediately
       * is called, cleaner_func is also called before the thread exits.
       */
      void dispatch_with_cleanup(threadpool from_me, dispatch_fn dispatch_to_here,
            void * arg, dispatch_fn cleaner_func, void* cleaner_arg);

      /**
       * destroy_threadpool kills the threadpool, causing
       * all threads in it to commit suicide, and then
       * frees all the memory associated with the threadpool.
       */
      void destroy_threadpool(threadpool destroyme);

      /**
       * destroy_threadpool_immediately cancels all threads in the threadpool immediately.
       * It is potentially dangerous to use with libraries that are not specifically
       * asynchronous cancel thread safe.  Also, without cleanup handlers, any dynamic
       * memory or system resource in use could potentially be left without a reference
       * to it.
       */
      void destroy_threadpool_immediately(threadpool destroymenow);

      static void waiting_reader_cleanup(void *arg);

      static void * do_work(void * owning_pool);

      static void etfprintf(struct timeval then, ...);
};

#include "TemplateThreadPool.tcc"
#endif
