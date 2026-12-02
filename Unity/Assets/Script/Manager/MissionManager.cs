using System;
using UnityEngine;

public class MissionManager : MonoBehaviour, ICoroutineRunner
{
    private static MissionManager _instance = null;

    public static MissionManager Instance
    {
        get
        {
            if(_instance == null)
            {
                GameObject managerObject = new GameObject("MissionManager");
                _instance = managerObject.AddComponent<MissionManager>();
            }
            return _instance;
        }
    }

    public event Action<MissionState> OnAnyMissionStateChanged;

    public BaseMission CurrentMission { get; private set; }
    public NPC CurrentMissionNPC { get; private set; }

    private MissionFactory _missionFactory = null;

    private void Awake()
    {
        if(_instance != null && _instance != this)
        {
            Destroy(gameObject);
            return;
        }

        _instance = this;
        DontDestroyOnLoad(gameObject);
    }

    private void OnDestroy()
    {
        if(_instance == this)
        {
            _instance = null;
        }
    }

    public void Initialize()
    {
        _missionFactory = new MissionFactory();
        _missionFactory.Initialize();
    }

    public static bool IsInstanceValid()
    {
        return _instance != null;
    }

    public void FailCurrentMission()
    {
        if(CurrentMission != null)
        {
            CurrentMission.FailedMission();
        }
    }

    public float GetMissionRemainingTime()
    {
        if(CurrentMission == null)
        {
            return -1f;
        }

        return CurrentMission.GetMinigameRemainingTime();
    }

    public float GetMissionTotalDuration()
    {
        if(CurrentMission == null)
        {
            return 0f;
        }

        return CurrentMission.GetMinigameTotalDuration();
    }

    private void RequestMission(MissionUnique missionUnique)
    {
        if(IsMissionRequest() == false)
        {
            return;
        }

        if(_missionFactory == null)
        {
            Debug.LogError($"## MissionManager ## RequestMission ## Error : Mission Factory Not Initialized ## MissionUnique : {missionUnique}");
            return;
        }

        CurrentMission = _missionFactory.CreateMission(missionUnique);
        if(CurrentMission != null)
        {
            CurrentMission.OnMissionStateChanged += OnMissionStateChanged;
            CurrentMission.Initialize();
        }
    }

    private void ClearCurrentMission()
    {
        if(CurrentMission != null)
        {
            CurrentMission.OnMissionStateChanged -= OnMissionStateChanged;
            CurrentMission = null;
        }

        PlayerCharacter player = GetPlayerCharacter();
        if(player != null)
        {
            player.ResetPlayer();
        }

        if(CurrentMissionNPC != null)
        {
            CurrentMissionNPC.Show();
        }
        CurrentMissionNPC = null;

        HideMainMissionWidget();
    }

    public void BeginMission(MissionUnique missionUnique, NPC npc)
    {
        MainMissionWidget mainMissionWidget = UIManager.Instance.GetUI<MainMissionWidget>(EUIType.MainMission);
        if(mainMissionWidget == null)
        {
            Debug.LogError($"## MissionManager ## BeginMission ## Error : MainMissionWidget Not Found ## MissionUnique : {missionUnique}");
            return;
        }

        if(CurrentMission != null)
        {
            return;
        }

        CurrentMissionNPC = npc;

        SetUICursorMode(true);

        mainMissionWidget.OnMissionButtonAction -= OnMissionButtonAction;
        mainMissionWidget.OnMissionButtonAction += OnMissionButtonAction;
        mainMissionWidget.Show();

        RequestMission(missionUnique);
    }

    public void CancelMission()
    {
        if(CurrentMission != null && CurrentMission.State == MissionState.Ready)
        {
            Debug.Log($"## MissionManager ## CancelMission ## Mission : {CurrentMission.GetType().Name}");

            CurrentMission.DisagreeMission();

            ClearCurrentMission();
        }
        else
        {
            HideMainMissionWidget();
        }
    }

    private void HideMainMissionWidget()
    {
        SetUICursorMode(false);

        MainMissionWidget mainMissionWidget = UIManager.Instance.GetUI<MainMissionWidget>(EUIType.MainMission);
        if(mainMissionWidget != null)
        {
            mainMissionWidget.OnMissionButtonAction -= OnMissionButtonAction;
            mainMissionWidget.Hide();
        }
    }

    private void ShowMissionResultWidget(MissionState resultState)
    {
        MissionResultWidget missionResultWidget = UIManager.Instance.GetUI<MissionResultWidget>(EUIType.MissionResult);
        if(missionResultWidget == null)
        {
            return;
        }

        SetUICursorMode(true);

        missionResultWidget.OnConfirmed -= OnMissionResultConfirmed;
        missionResultWidget.OnConfirmed += OnMissionResultConfirmed;
        missionResultWidget.SetResultState(resultState);
        missionResultWidget.Show();
    }

    private void HideMissionResultWidget()
    {
        MissionResultWidget missionResultWidget = UIManager.Instance.GetUI<MissionResultWidget>(EUIType.MissionResult);
        if(missionResultWidget != null)
        {
            missionResultWidget.OnConfirmed -= OnMissionResultConfirmed;
            missionResultWidget.Hide();
        }
    }

    private void SetUICursorMode(bool uiMode)
    {
        Cursor.lockState = uiMode == true ? CursorLockMode.None : CursorLockMode.Locked;
        Cursor.visible = uiMode;

        PlayerCharacter player = GetPlayerCharacter();
        if(player != null)
        {
            player.SetMovementLocked(uiMode);
        }
    }

    public void OnMissionButtonAction(MissionButtonAction action)
    {
        if(CurrentMission == null || CurrentMission.State != MissionState.Ready)
        {
            return;
        }

        if(action == MissionButtonAction.Left)
        {
            PlayerCharacter player = GetPlayerCharacter();
            if(player == null)
            {
                Debug.LogError("## MissionManager ## OnMissionButtonAction ## Error : Player Not Found");
                return;
            }

            player.SetPlayMode(PlayMode.Defense);
            CurrentMission.AgreeMission(player);
            if(CurrentMissionNPC != null)
            {
                CurrentMissionNPC.Hide();
            }
            UIManager.Instance.SetDefenseHUDVisible(true);
            HideMainMissionWidget();
        }
        else
        {
            CancelMission();
        }
    }

    public void OnMissionResultConfirmed()
    {
        HideMissionResultWidget();

        ClearCurrentMission();
    }

    private void OnMissionStateChanged(MissionState newState)
    {
        if(newState == MissionState.Ready || newState == MissionState.InProgress)
        {
            MainMissionWidget mainMissionWidget = UIManager.Instance.GetUI<MainMissionWidget>(EUIType.MainMission);
            if(mainMissionWidget != null)
            {
                mainMissionWidget.SetWidgetState(newState);
            }
        }
        else if(newState == MissionState.Succeeded || newState == MissionState.Failed)
        {
            UIManager.Instance.SetDefenseHUDVisible(false);
            ShowMissionResultWidget(newState);
        }

        OnAnyMissionStateChanged?.Invoke(newState);
    }

    private bool IsMissionRequest()
    {
        return CurrentMission == null;
    }

    private PlayerCharacter GetPlayerCharacter()
    {
        return CharManager.Instance.Player;
    }
}// end class
