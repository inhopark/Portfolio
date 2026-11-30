using UnityEngine;
using UnityEngine.InputSystem;

public class MainController : MonoBehaviour, ICoroutineRunner
{
    private readonly MissionAutoCycleController _autoCycleController = new MissionAutoCycleController();

    private void Awake()
    {
        InitManager();
    }

    private void Start()
    {
        _autoCycleController.Initialize(this, CharManager.Instance.Player);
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
        _autoCycleController.Deinitialize();
    }

    public void ToggleAutoCycleMode()
    {
        _autoCycleController.ToggleAutoCycleMode();
    }

    private void InitManager()
    {
        UIManager.Instance.Initialize();
        CharManager.Instance.Initialize();
    }
}// end class
