#define PLATFORM_WINDOW_IMPLEMENTATIONS 1

#define BONSAI_DEBUG_SYSTEM_API 1
#define BONSAI_DEBUG_SYSTEM_LOADER_API 1

#include <bonsai_stdlib/bonsai_stdlib.h>
#include <bonsai_stdlib/bonsai_stdlib.cpp>

#include <engine/engine.h>
#include <engine/engine.cpp>

/* #include <bonsai_debug/headers/win32_pmc.cpp> */


#if 0
void
Debug_BeginPMCMonitoring(pmc_kernel_session *Session)
{
  pmc_counter pmc0{  L"DCMiss", 1, 50 };
  pmc_counter pmc1{  L"DCAccess", 1, 49 };

  /* pmc_counter pmc0{  L"DCacheMisses", 1, 8 }; */
  /* pmc_counter pmc1{  L"ICacheMisses", 1, 9 }; */

  /* pmc_counter pmc0{  L"ICMiss ", 1, 95 }; */
  /* pmc_counter pmc1{  L"ICFetch", 1, 94 }; */

  /* pmc_counter pmc0{  L"DCacheMisses", 1, 8 }; */
  /* pmc_counter pmc1{  L"DCacheAccesses", 1, 21 }; */

/*     pmc_counter pmc0{  L"ICacheMisses", 1, 9 }; */
/*     pmc_counter pmc1{  L"ICacheIssues", 1, 20 }; */

  Session->start({});
  /* Session->start({pmc0}); */
  /* Session->start({pmc0, pmc1}); */
}

void Debug_EndAndReportPMCMonitoring(pmc_kernel_session *Session)
{
  Session->stop();

  std::cout << "++++++RESULTS+++++++" << std::endl;

  auto results = Session->results();

  auto t0 = results[pmc0];
  auto t1 = results[pmc1];

  /* DebugLine("Total %s : %llu", pmc0.Name, t0); */
  /* DebugLine("Total %s : %llu", pmc1.Name, t1); */

  std::wcout << "Total " << pmc0.Name << "(" << t0 << ")" << std::endl;
  std::wcout << "Total " << pmc1.Name << "(" << t1 << ")" << std::endl;

  std::cout << "Ratio: " << SafeDivide0((double)t0, (double)t1) << std::endl;
}
#endif

link_internal void
PrintFiles(file_traversal_node *Node)
{
  switch (Node->Type)
  {
    InvalidCase(FileTraversalType_None);

    case FileTraversalType_File:
    {
      DebugLine("File (%S)(%S)", Node->Dir, Node->Name);
    } break;

    case FileTraversalType_Dir:
    {
      DebugLine("Dir  (%S)(%S)", Node->Dir, Node->Name);
    } break;
  }
}


s32
main( s32 ArgCount, const char ** Args )
{
#if 0
  /* for (const auto& pmc : query_available_pmc()) { */
  /*     std::wcout << pmc.Name << "(" << pmc.native_source << ")" << std::endl; */
  /* } */
  AMD_CheckSupportedCounters();
  pmc_kernel_session Session;
  /* Debug_BeginPMCMonitoring(&PMCSession); */
  /* pmc_counter pmc0{  L"DCMiss", 1, 50 }; */
  /* pmc_counter pmc1{  L"DCAccess", 1, 49 }; */
  pmc_counter pmc0{  L"DCacheMisses", 1, 8 };
  pmc_counter pmc1{  L"ICacheMisses", 1, 9 };
  /* pmc_counter pmc0{  L"ICMiss ", 1, 95 }; */
  /* pmc_counter pmc1{  L"ICFetch", 1, 94 }; */
  /* pmc_counter pmc0{  L"DCacheMisses", 1, 8 }; */
  /* pmc_counter pmc1{  L"DCacheAccesses", 1, 21 }; */
  // pmc_counter pmc0{  L"ICacheMisses", 1, 9 };
  // pmc_counter pmc1{  L"ICacheIssues", 1, 20 };
  /* Session.start({}); */
  /* Session.start({pmc0}); */
  Session.start({pmc0, pmc1});
#endif

  if (!SearchForProjectRoot()) { Error("Couldn't find root dir, exiting."); return 1; }
  Info("Found Bonsai Root : %s", GetCwd() );

  engine_resources EngineResources_ = {};
  engine_resources *EngineResources = &EngineResources_;
  engine_resources *Engine = &EngineResources_;

  cs ProjectSwitcherGameLibName = CSzs("./bin/game_libs/project_and_level_picker_loadable" PLATFORM_RUNTIME_LIB_EXTENSION);
  EngineResources->GameLibFile = HotReloadableFile(ProjectSwitcherGameLibName);

  switch (ArgCount)
  {
    case 1:  {} break;
    case 2:  { EngineResources->GameLibFile = HotReloadableFile(CS(Args[1], Length(Args[1])+1)); } break;
    default: { Error("Invalid number of arguments"); } break;
  }


  /* bonsai_level */ 
  /* if (EndsWith(GameLibName, CSz(".level"))) */
  /* { */
  /*   // We asked to open a level manifest.  Parse it. */
  /* } */

  // First we load DLLs and initialize API structs.  We have to do this first
  // because InitializeBonsaiStdlib requires that we pass the GameApi so it can
  // kick off the worker threads.
  //
  application_api *GameApi   = &EngineResources->Stdlib.AppApi;
  engine_api      *EngineApi = &EngineResources->EngineApi;

  /* u64 LastGameLibTime = GetLastModifiedtime(EngineResources->GameLibName); */
  {
    Engine->GameLib = OpenLibrary(EngineResources->GameLibFile.File.Path);
    if (!Engine->GameLib) { Error("Loading GameLib :( "); return 1; }

    if (!InitializeApplicationApi(GameApi, Engine->GameLib)) { Error("Initializing GameApi :( "); return 1; }

    if (!InitializeEngineApi(EngineApi, Engine->GameLib)) { Error("Initializing EngineApi :( "); return 1; }
  }

  memory_arena BootstrapArena = {};

  {
    temp_memory_handle TempHandle = BeginTemporaryMemory(&BootstrapArena);
    EngineResources->Settings = ParseEngineSettings(CSz("settings.init"), &BootstrapArena);
  }

  EngineResources->Stdlib.Plat.ScreenDim = V2(SettingToValue(EngineResources->Settings.Graphics.WindowStartingSize));

  // NOTE(Jesse): Not creating off the AppApi because then we have to restart the threadpool
  // when we reload, and I'm being lazy
  // @app_api_threadpool_restart_on_reload
  //
  /* thread_main_callback_type Procs[2] = { EngineApi->RenderThread_Main, EngineApi->TransferThread_Main }; */
  thread_main_callback_type Procs[5] = {
    RenderThread_Main,
    TransferThread_Main,
    DefaultWorkerThread,
    DefaultWorkerThread,
    DefaultWorkerThread,
  };

  Engine->Stdlib.WorkerThreadProcs = ThreadMainCallbackTypeBuffer(Procs, ArrayCount(Procs));

  auto Flags = bonsai_init_flags( BonsaiInit_OpenWindow            |
                                  BonsaiInit_Renderer2D            |
                                  BonsaiInit_Audio                 |
                                  BonsaiInit_LaunchThreadPool      |
                                  BonsaiInit_InitDebugSystem       |
                                  BonsaiInit_ProfileContextSwitches );

  if (!InitializeBonsaiStdlib(Flags, GameApi, &EngineResources->Stdlib, &BootstrapArena, EngineResources))
  {
    Error("Initializing bonsai stdlib failed");
    return 1;
  }

  Assert(EngineResources->Stdlib.ThreadStates);

  Ensure( EngineApi->OnLibraryLoad(EngineResources) );
  Ensure( Bonsai_Init(EngineResources) ); // <-- EngineResources now initialized

  ParseEngineHotkeys(CSz("hotkeys.init"), &EngineResources->Settings.Hotkeys, &EngineResources->Stdlib.Plat.Input, &EngineResources->Heap);

  UNPACK_STDLIB(&EngineResources->Stdlib);

  DEBUG_REGISTER_ARENA(&BootstrapArena, 0);

  // Engine initialized, worker and render threads running, game code can do anything here.
  //
  thread_local_state *MainThread = GetThreadLocalState(ThreadLocal_ThreadIndex);
  if (GameApi->GameInit)
  {
    EngineResources->GameState = GameApi->GameInit(EngineResources, MainThread);
    if (!EngineResources->GameState) { Error("Initializing Game :( "); return 1; }
  }


  /*
   *  Main Game loop
   */

  r64 LastMs = GetHighPrecisionClock();
  while (Os->ContinueRunning)
  {
    /* Info("Frame (%d)", EngineResources->FrameIndex); */

    /* u32 CSwitchEventsThisFrame = CSwitchEventsPerFrame; */
    /* CSwitchEventsPerFrame = 0; */
    /* DebugLine("%u", CSwitchEventsThisFrame); */

    TIMED_BLOCK("Frame Preamble");

    if (Plat->dt > 0.1f)
    {
      Warn("DT exceeded 100ms, truncating to 33.33ms");
      Plat->dt = 0.03333f;
    }

    if (Plat->Input.Escape.Clicked)
    {
      if (StringsMatch(EngineResources->GameLibFile.File.Path, ProjectSwitcherGameLibName))
      {
        Os->ContinueRunning = False;
        break;
      }
      else
      {
        EngineResources->GameLibFile.File.Path = ProjectSwitcherGameLibName;
        EngineResources->GameLibFile.LastModified = 0;
      }
    }

    DEBUG_FRAME_BEGIN(&EngineResources->Stdlib.Ui,
        Plat->dt,
        EngineResources->Settings.Hotkeys.Debug_ToggleMenu->Clicked,
        EngineResources->Settings.Hotkeys.Debug_ToggleProfiling->Clicked);


    /* DEBUG_FRAME_RECORD(Debug_RecordingState, &Hotkeys); */

    END_BLOCK("Frame Preamble");

    /* TIMED_BLOCK("Network Ops"); */
    /*   if (IsDisconnected(&Plat->Network)) { ConnectToServer(&Plat->Network); } */
    /* END_BLOCK("Network Ops"); */

    EngineApi->FrameBegin(EngineResources);

    /* SplitAndQueueOctreeNodesForInit(EngineResources); // Have to call this at least once */

      TIMED_BLOCK("GameMain");
        GameApi->GameMain(EngineResources, MainThread);
      END_BLOCK("GameMain");

      EngineApi->Simulate(EngineResources);

      /* DrainQueue(Plat, &Plat->HighPriority, MainThread, GameApi); */
      while (work_queue_job *Job = PopNextJob(Plat, &Plat->HighPriority))
      {
        HandleJob(Job, GetThreadLocalState(ThreadLocal_ThreadIndex), GameApi);
      }

      WaitForWorkerThreads(&Plat->HighPriorityWorkerCount);

    EngineApi->FrameEnd(EngineResources);


    EngineApi->Render(EngineResources);

    Assert(FutexIsSignaled(&EngineResources->Graphics.RenderGate) == False);

    DEBUG_FRAME_END(Plat->dt);


#if 0
    // NOTE(Jesse): We can't hold strings from PlatformTraverseDirectoryTreeUnordered
    // across frame boundaries because transient memory gets cleared, so this
    // has to happen after the update and before the end of the frame.
    if ( EngineResources->RequestedGameLibReloadNode.Name.Count )
    {
      Info("Requesting hot-reload of game lib (%S)", EngineResources->RequestedGameLibReloadNode.Name);

      // TODO(Jesse)(leak): We probably don't want to just leak these strings..
      EngineResources->GameLibFile.File.Name = Cast(char*, ConcatZ( EngineResources->RequestedGameLibReloadNode.Dir, CSz("/"), EngineResources->RequestedGameLibReloadNode.Name, &BootstrapArena ));
      EngineResources->GameLibFile.LastModified = 0;

      EngineResources->RequestedGameLibReloadNode = {};
    }
#endif

#if !EMCC
    u64 NewTime = FileIsNew(&EngineResources->GameLibFile);
    cs RequestedLevel = EngineResources->RequestedLevelFile;
    EngineResources->RequestedLevelFile = {};
    if (NewTime || RequestedLevel.Count)
    {
      if (NewTime) { Info("Reloading Game Lib"); }

      // Level loads and library switches both require a hard reset.
      if (RequestedLevel.Count || Engine->GameLibFile.LastModified == 0)
      {
        FreeOctreeChildren(EngineResources, &EngineResources->World->Root);
        hard_reset_flags Flags = RequestedLevel.Count ? HardResetFlag_None : HardResetFlag_NoResetCamera;
        HardResetEngine(EngineResources, Flags);
      }
      // NOTE(Jesse): We reloaded the game lib, soft reset and reload game code
      else
      {
        ShutdownWorkerThreads(Plat);

        SoftResetEngine(EngineResources);
        HotReloadExecutableCode(Engine);

        {
          SignalFutex(&Plat->WorkerThreadsReady);
          LaunchWorkerThreads(Plat, GameApi, &Engine->Stdlib.WorkerThreadProcs);
          WaitForWorkers(&Plat->WorkerThreadsReady);
          UnsignalFutex(&Plat->WorkerThreadsReady);
        }

      }
      if (NewTime)
      {
        Engine->GameLibFile.LastModified = NewTime;
        Info("Game Reload Success");
      }

      if (RequestedLevel.Count)
      {
        EngineApi->LoadLevel(EngineResources, RequestedLevel, MainThread);
        HeapDeallocate(&Engine->Heap, (void*)RequestedLevel.Start);
      }
    }

#endif // EMCC

#if 0
    {
      /* s32 ChunksQueued = SplitAndQueueOctreeNodesForInit(EngineResources); // Have to call this at least once */

      for (;;)
      {
        r64 CurrentMS = GetHighPrecisionClock();
        r64 ThisMs = (CurrentMS - LastMs);
        r64 TargetMs = 32.0;
        s32 MSUntilFrameTime = Max(0, SafeTruncateToS32(TargetMs - ThisMs));

        if (MSUntilFrameTime > 10)
        {
          /* ChunksQueued += SplitAndQueueOctreeNodesForInit(EngineResources); */
          SleepMs(4);
        }
        else
        {
          SleepMs(u32(MSUntilFrameTime));
          break;
        }
      }
      /* PushHistogramDataPoint(u64(ChunksQueued)); */
    }
#endif

    {
      r64 CurrentMS = GetHighPrecisionClock();
      r64 DT = (CurrentMS - LastMs) / 1000.0; // dt is in seconds
      LastMs = CurrentMS;

      /* Info("DT(%.2f)", DT); */

      Plat->dt = r32(DT);
      Plat->GameTime += r32(DT);

      Assert(ThreadLocal_ThreadIndex == 0);
      thread_local_state *TLS = GetThreadLocalState(ThreadLocal_ThreadIndex);
      Ensure( RewindArena(TLS->TempMemory) );

      MAIN_THREAD_ADVANCE_DEBUG_SYSTEM(r32(DT), Engine->FrameIndex);
    }
  }

#if 0
  Debug_EndAndReportPMCMonitoring(&PMCSession);
#endif

#if 0
  /* Session.stop(); */
  /* std::cout << "++++++RESULTS+++++++" << std::endl; */
  /* auto results = Session.results(); */

  auto t0 = results[pmc0];
  auto t1 = results[pmc1];

  /* DebugLine("Total %s : %llu", pmc0.Name, t0); */
  /* DebugLine("Total %s : %llu", pmc1.Name, t1); */

  std::wcout << "Total " << pmc0.Name << "(" << t0 << ")" << std::endl;
  std::wcout << "Total " << pmc1.Name << "(" << t1 << ")" << std::endl;

  std::cout << "Ratio: " << SafeDivide0((double)t0, (double)t1) << std::endl;

#endif

  Info("Shutting Down");

  ShutdownWorkerThreads(Plat);
  CloseLibrary(Engine->GameLib);

  Terminate(Os, Plat);
  Info("Exiting");

  return 0;
}
