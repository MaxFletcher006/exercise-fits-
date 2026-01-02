void b_massfit(){

  TFile *file = TFile::Open("../data.root");
  TDirectory *dir = (TDirectory*)file->Get("TupleDSTBu2JpsiK1");
  TTree *tree = (TTree*)dir->Get("MyTuple");

  TH1F *h1 = new TH1F(
    "h1",
    "B^{+} #rightarrow J/#psi K^{+};M(B) [MeV/c^{2}];Entries",
    50, 5230, 5320
  );

  h1->GetYaxis()->SetRangeUser(0,10000);
  h1->SetLineColor(kBlack);
  h1->SetMarkerStyle(20);
  h1->SetMarkerSize(0.7);
  h1->SetStats(0);

  tree->Draw("B_M>>h1");

  TF1 *fit_func = new TF1(
    "fit_func",
    "[0]/(sqrt(2*TMath::Pi())*[2]) * exp(-0.5*((x-[1])/[2])^2) + [3] + [4]*x + [5]*x*x",
    5230, 5320
  );


  fit_func->SetParameters(35000, 5279.5, 15, 1000, 1.0, 0.1, 0.01);
  fit_func->SetParLimits(1, 5260, 5300);
  fit_func->SetParLimits(2, 0, 30);
  fit_func->SetLineColor(kRed);
  fit_func->SetLineWidth(3);

  h1->Fit("fit_func", "R");

  TF1 *f_sig = new TF1(
   "f_sig",
   "[0]/(sqrt(2*TMath::Pi())*[2]) * exp(-0.5*((x-[1])/[2])^2) + [3] + [4]*x + [5]*x*x",
   5230, 5320
  );

  f_sig->SetParameters(
    fit_func->GetParameter(0),
    fit_func->GetParameter(1),
    fit_func->GetParameter(2),
    fit_func->GetParameter(3),
    fit_func->GetParameter(4),
    fit_func->GetParameter(5)
  );

  f_sig->SetLineColor(kBlue+1);
  f_sig->SetLineWidth(3);
  f_sig->SetLineStyle(2);
  f_sig->Draw("same");

/**
  TF1 *f_bg = new TF1(
    "f_bg",
    "[0] + [1]*x",
    5200, 5350
  );

  f_bg->SetParameters(
    fit_func->GetParameter(3),
    fit_func->GetParameter(4)
  );


  f_bg->SetLineColor(kGreen+2);
  f_bg->SetLineWidth(3);
  f_bg->SetLineStyle(7);
  f_bg->Draw("same");
*/

  TLegend *leg = new TLegend(0.12, 0.65, 0.45, 0.88);
  leg->SetBorderSize(0);
  leg->SetFillStyle(0);
  leg->SetTextSize(0.035);

  leg->AddEntry(h1, "Data", "lep");
  leg->AddEntry(fit_func, "Total fit", "l");
  leg->AddEntry(f_sig, "Signal (Gaussian)", "l");
  //leg->AddEntry(f_bg, "Background", "l");

  leg->Draw();

  TLatex latex;
  latex.SetNDC();
  latex.SetTextSize(0.035);

  latex.DrawLatex(0.60, 0.83,
    Form("M_{B} = %.1f #pm %.1f MeV/c^{2}",
      fit_func->GetParameter(1),
      fit_func->GetParError(1))
  );

  latex.DrawLatex(0.65, 0.78,
    Form("#sigma = %.1f #pm %.1f MeV/c^{2}",
      fit_func->GetParameter(2),
      fit_func->GetParError(2))
  );

}

