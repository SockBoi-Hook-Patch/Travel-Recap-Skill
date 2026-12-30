import json,sys,unittest,tempfile,subprocess
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
SK=ROOT/'plugins/travel-recap-skill/skills/travel-recap-skill'
sys.path.insert(0,str(SK/'scripts'))
from import_trips import convert
from routes import prepare
class Tests(unittest.TestCase):
    def test_manifests(self):
        for path in ('.agents/plugins/marketplace.json','.claude-plugin/marketplace.json'):
            info=json.loads((ROOT/path).read_text())
            s=info['plugins'][0]['source']
            self.assertEqual((s['path'] if isinstance(s,dict) else s),'./plugins/travel-recap-skill')
        for platform in ['.codex-plugin','.claude-plugin']:
            self.assertEqual(json.loads((SK.parents[1]/platform/'plugin.json').read_text())['name'],'travel-recap-skill')
        self.assertTrue((SK/'SKILL.md').read_text().startswith('---\nname: travel-recap-skill\n'))
    def test_cross_date_line(self):
        doc=convert(SK/'assets/sample-timeline.json',2027,None)
        leg=prepare(doc,None)[0]
        self.assertEqual(leg['mode'],'plane')
        self.assertTrue(8200<leg['km']<8400)
        self.assertLess(abs(leg['track'][-1][0]-leg['track'][0][0]),18000)
        self.assertEqual(convert(SK/'assets/sample-timeline.json',2028,None)['other_years_skipped'],1)
    def test_csv(self):
        doc=convert(SK/'assets/sample.csv',2027,None)
        legs=prepare(doc,None)
        self.assertAlmostEqual(legs[0]['km'],legs[1]['km'])
        self.assertEqual(legs[1]['prior'],legs[0]['km'])
        doc['legs'][0]['mode']='car'
        with self.assertRaises(ValueError):prepare(doc,None)
    def test_legacy_geojson_gpx(self):
        with tempfile.TemporaryDirectory() as tmp:
            f=Path(tmp)/'test.json'
            f.write_text('{"timelineObjects":[{"activitySegment":{"activityType":"IN_BUS","duration":{"startTimestamp":"2027-04-21T09:00:00Z"},"startLocation":{"latitudeE7":100000000,"longitudeE7":5000000},"endLocation":{"latitudeE7":105000000,"longitudeE7":10000000}}}]}')
            self.assertEqual(convert(f,2027,None)['legs'][0]['mode'],'bus')
            f.write_text('{"features":[{"type":"Feature","properties":{"date":"2027-01-01","mode":"walk"},"geometry":{"type":"LineString","coordinates":[[1,2],[1,2.003]]}}]}')
            self.assertEqual(convert(f,2027,None)['legs'][0]['mode'],'walk')
            f=f.with_suffix('.gpx')
            f.write_text('<gpx><trk><trkseg><trkpt lat="3" lon="1"><time>2027-01-08T01:00:00Z</time></trkpt><trkpt lat="3.1" lon="1.1"/></trkseg></trk></gpx>')
            self.assertEqual(convert(f,2027,None)['legs'][0]['route'][0],[1,3])
    def test_plan(self):
        with tempfile.TemporaryDirectory() as tmp:
            out=Path(tmp)/'demo'
            subprocess.run([sys.executable,SK/'scripts/recap.py',SK/'assets/demo.json','--plan','--out',out],check=True)
            doc=json.loads((out/'plan.json').read_text())
            self.assertEqual(len(doc['legs']),5)
            self.assertAlmostEqual(doc['km'],3374.4732,places=2)
if __name__=='__main__':unittest.main()
