using System;
using UnityEngine;
using UnityEngine.InputSystem;

public class MainController : MonoBehaviour, ICoroutineRunner
{
    private const string AutoCycleCommandLineArg = "-autoCycle";

    private readonly MissionAutoCycleController _autoCycleController = new MissionAutoCycleController();

    private void Awake()
    {
        InitManager();
    }

    private void Start()
    {
        _autoCycleController.Initialize(this, CharManager.Instance.Player);

        StartAutoCycleFromCommandLine();
    }

    private void Update()
    {
        if(Keyboard.current != null && Keyboard.current.f8Key.wasPressedThisFrame == true)
        {
            ToggleAutoCycleMode();
        }
    }

    private void OnDestroy()
    {
        _autoCycleController.OnAutoCycleCompleted -= OnAutoCycleCompleted;
        _autoCycleController.Deinitialize();
    }

    public void ToggleAutoCycleMode()
    {
        _autoCycleController.ToggleAutoCycleMode();
    }

    private void StartAutoCycleFromCommandLine()
    {
        if(IsAutoCycleCommandLine() == false)
        {
            return;
        }

        _autoCycleController.OnAutoCycleCompleted += OnAutoCycleCompleted;
        ToggleAutoCycleMode();

        if(_autoCycleController.IsEnabled() == false)
        {
            Debug.LogError("## MainController ## StartAutoCycleFromCommandLine ## Error : AutoCycle Start Failed");
            Application.Quit(1);
        }
    }

    private void OnAutoCycleCompleted(MissionState resultState)
    {
        _autoCycleController.OnAutoCycleCompleted -= OnAutoCycleCompleted;

        int exitCode = resultState == MissionState.Succeeded ? 0 : 1;
        Debug.Log($"## MainController ## OnAutoCycleCompleted ## ResultState : {resultState} ## ExitCode : {exitCode}");

        Application.Quit(exitCode);
    }

    private void InitManager()
    {
        UIManager.Instance.Initialize();
        CharManager.Instance.Initialize();
    }

    private bool IsAutoCycleCommandLine()
    {
        string[] args = Environment.GetCommandLineArgs();
        foreach (string arg in args)
        {
            if(string.Equals(arg, AutoCycleCommandLineArg, StringComparison.OrdinalIgnoreCase) == true)
            {
                return true;
            }
        }
        return false;
    }
}// end class
