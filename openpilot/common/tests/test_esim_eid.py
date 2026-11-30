from openpilot.common.esim import lpa
from openpilot.common.test import OpenpilotTestCase

EID = "89049032123451234512345678901235"


class FakeClient:
  """Answers every command to the eUICC with the same response."""
  def __init__(self, response: str):
    self.response = bytes.fromhex(response)
    self.commands: list[bytes] = []

  def send_apdu(self, apdu: bytes) -> tuple[bytes, int, int]:
    self.commands.append(apdu)
    return self.response, 0x90, 0x00


class TestGetEid(OpenpilotTestCase):
  def test_reads_the_eid(self):
    client = FakeClient("BF3E12" + "5A10" + EID)
    assert lpa.get_eid(client) == EID
    # one STORE DATA command carrying GetEuiccDataRequest with the tag list "5A" (the EID)
    assert client.commands == [bytes.fromhex("80E2910006" + "BF3E035C015A")]

  def test_answer_without_an_eid_is_an_error(self):
    with self.assertRaises(RuntimeError):
      lpa.get_eid(FakeClient("BF3E00"))
