Public Class setupform

    Private Sub setupform_Load(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles MyBase.Load
        Me.TopMost = True
        ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        gesetlb1.Text = geset(1)
        gesetlb2.Text = geset(2)
        gesetlb3.Text = geset(3)
        gesetlb4.Text = geset(4)
        ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        Timer1.Interval = 100
        Timer1.Enabled = True
    End Sub

    Private Sub setpusbutt1_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles setpusbutt1.Click
        Dim i = pus_cnt
        caculbr = setpuslb.Text
        caculbll = pusupdatalb.Text
        caculblr = pusdowndatalb.Text
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        setpuslb.Text = caculbr
        setpus(i + 1) = caculbr
        std((i + 1) * 2 - 1) = caculbr Mod 256
        std((i + 1) * 2) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub swbutt_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles swbutt.Click
        Dim k = watt_cnt
        caculbr = swmlb.Text
        caculbll = wattupdatalb.Text
        caculblr = wattdowndatalb.Text
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        swmlb.Text = caculbr
        swm(k + 1) = caculbr
        watt((k + 1) * 2 - 1) = caculbr Mod 256
        watt((k + 1) * 2) = (caculbr \ 256) Mod 256
        wabut_f = True
    End Sub

    Private Sub gesetbutt1_Click_1(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles gesetbutt1.Click
        caculbr = gesetlb1.Text
        caculbll = 0
        caculblr = 300
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        gesetlb1.Text = caculbr
        std(55) = caculbr Mod 256
        std(56) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub gesetbutt2_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles gesetbutt2.Click
        caculbr = gesetlb2.Text
        caculbll = 0
        caculblr = 250
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        gesetlb2.Text = caculbr
        std(57) = caculbr Mod 256
        std(58) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub gesetbutt3_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles gesetbutt3.Click
        caculbr = gesetlb3.Text
        caculbll = 0
        caculblr = 250
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        gesetlb3.Text = caculbr
        std(59) = caculbr Mod 256
        std(60) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub gesetbutt4_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles gesetbutt4.Click
        caculbr = gesetlb4.Text
        caculbll = 0
        caculblr = 250
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        gesetlb4.Text = caculbr
        std(61) = caculbr Mod 256
        std(62) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub Timer1_Tick(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles Timer1.Tick
        Dim i, k As Integer
        i = pus_cnt
        pusupdata(24) = setpus(19)
        pusupdata(25) = setpus(21)
        pusupdata(26) = setpus(23)
        pusdowndata(24) = setpus(20)
        pusdowndata(25) = setpus(22)
        pusdowndata(26) = setpus(24)
        pustextlb.Text = pustext(i)
        pusupdatalb.Text = pusupdata(i)
        pusdowndatalb.Text = pusdowndata(i)
        pusinilb.Text = pusini(i)
        pusunitlb.Text = pusunit(i)
        setpuslb.Text = setpus(i + 1)
        ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        swd(1) = ((swu(1) - swm(1)) * swm(2)) \ 1024
        swd(2) = swd(1)
        swd(3) = ((swu(3) - swm(3)) * swm(4)) \ 1024
        swd(4) = swd(3)
        swd(5) = ((swu(5) - swm(5)) * swm(6)) \ 1024
        swd(6) = swd(5)
        swd(7) = ((swu(7) - swm(7)) * swm(8)) \ 1024
        swd(8) = swd(7)
        swd(9) = ((swu(9) - swm(9)) * swm(10)) \ 1024
        swd(10) = swd(9)
        swd(11) = ((swu(11) - swm(11)) * swm(12)) \ 1024
        swd(12) = swd(11)
        ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        k = watt_cnt
        watttextlb.Text = watttext(k)
        wattupdatalb.Text = wattupdata(k)
        wattdowndatalb.Text = wattdowndata(k)
        wattinilb.Text = wattini(k)
        swulb.Text = swu(k + 1)
        swdlb.Text = swd(k + 1)
        swmlb.Text = swm(k + 1)
    End Sub

    Private Sub pusbackbut_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles pusbackbut.Click
        If pus_cnt = 0 Then
            pusbackbut.Visible = False
            pusnextbut.Visible = True
        Else
            pus_cnt = pus_cnt - 1
            pusnextbut.Visible = True
        End If
    End Sub

    Private Sub pusnextbut_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles pusnextbut.Click
        If pus_cnt = 26 Then
            pusbackbut.Visible = True
            pusnextbut.Visible = False
        Else
            pus_cnt = pus_cnt + 1
            pusbackbut.Visible = True
        End If
    End Sub

    Private Sub wattbackbut_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles wattbackbut.Click
        If watt_cnt = 0 Then
            wattbackbut.Visible = False
            wattnextbut.Visible = True
        Else
            watt_cnt = watt_cnt - 1
            wattnextbut.Visible = True
        End If
    End Sub

    Private Sub wattnextbut_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles wattnextbut.Click
        If watt_cnt = 11 Then
            wattbackbut.Visible = True
            wattnextbut.Visible = False
        Else
            watt_cnt = watt_cnt + 1
            wattbackbut.Visible = True
        End If
    End Sub

    Private Sub pusexitbut_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles pusexitbut.Click
        Me.TopMost = False
        Me.Close()
    End Sub

    Private Sub wattexitbut_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles wattexitbut.Click
        Me.TopMost = False
        Me.Close()
    End Sub

    Private Sub gesetexitbut_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles gesetexitbut.Click
        Me.TopMost = False
        Me.Close()
    End Sub
End Class